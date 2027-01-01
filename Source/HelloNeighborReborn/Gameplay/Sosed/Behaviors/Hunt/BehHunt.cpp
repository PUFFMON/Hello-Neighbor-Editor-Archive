#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Parrot.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"

UBehHunt::UBehHunt()
	: m_pTargetControlPoint(NULL)
	, m_nStep(0)
	, m_pUnused80(NULL)
	, m_pCurrentTask(NULL)
{
	m_strName = TEXT("BehHunt");
	m_eClassType = BEH_HUNT;
	m_bTickAlways = true;
}

void UBehHunt::OnDestroy()
{
	if (m_pSosed->m_eState == ENeighborState::NS_HUNT)
	{
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}

void UBehHunt::OnStart()
{
	m_fSearchEndTime = GetWorld()->GetTimeSeconds() + 35.0f;
	ResetControlPoints();
	Refresh();
}

void UBehHunt::OnTick(float DeltaTime)
{
	if (GetWorld()->GetTimeSeconds() >= m_fSearchEndTime && !m_pSosed->IsVisibleHuman())
	{
		m_pSosed->SetState(ENeighborState::NS_IDLE);
		m_eExitCode = SUCCESS_CODE;
	}
}

bool UBehHunt::OnScanChanged(bool bInterrupt)
{
	if (bInterrupt)
	{
		Refresh();
	}
	return true;
}

void UBehHunt::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 37)
	{
		if (m_nStep == 1)
		{
			if (eExitCode == SUCCESS_CODE)
			{
				m_pSosed->SetAngle(m_pTargetControlPoint->GetActorRotation().Yaw);
				CreateBehavior<UBehLookAround>(this);
				m_nStep = 2;
				return;
			}
		}
		else if (m_nStep != 2)
		{
			return;
		}
		m_pTargetControlPoint->m_eState = PS_POINT_VERIFIED;
		Refresh();
	}
	else if (m_nState == 52)
	{
		if (m_pCurrentTask->m_bResetPoints)
		{
			ResetControlPoints();
		}
		m_pSosed->RemoveScanTask(m_pCurrentTask);
		m_pCurrentTask = NULL;
		Refresh();
	}
}

bool UBehHunt::OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	if (!m_pSosed->m_bCanSee && Sound.Category != ESoundCategory::FSC_Danger)
	{
		return true;
	}
	if (pActor && m_pSosed->m_ScanTasks[0].Num() != 0 && m_pSosed->m_ScanTasks[0][0].m_pObject == pActor)
	{
		pActor->SetInspected(true);
		return true;
	}
	m_pSosed->CutBehaviors(this);
	FScanResult Noise;
	Noise.m_nType = 2;
	Noise.m_fLoudness = 1.0f;
	if (!pActor)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
		Noise.m_vLocation = Location;
	}
	else
	{
		Noise.m_pObject = pActor;
		if (pActor->GetClass()->IsChildOf(AHandset::StaticClass()))
		{
		}
		else if (pActor->GetClass()->IsChildOf(AVideoCamera::StaticClass()))
		{
			Noise.m_vLocation = Location;
		}
		else if (pActor->GetClass()->IsChildOf<AParrot>())
		{
			Noise.m_vLocation = Location;
		}
		else
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
			if (pActor->IsA(AWindow::StaticClass()))
			{
				Noise.m_vLocation = Location;
			}
		}
	}
	m_pSosed->AddScanTask(0, FScanTask(Noise, 0, true));
	Refresh();
	return true;
}

bool UBehHunt::OnLook(AFlatActor* pActor)
{
	if (m_pSosed->m_ScanTasks[0].Num() != 0 && m_pSosed->m_ScanTasks[0][0].m_pObject == pActor)
	{
		return true;
	}
	m_pSosed->CutBehaviors(this);
	FScanResult Noise;
	Noise.m_vLocation = pActor->m_vStartLocation;
	Noise.m_fLoudness = 1.0f;
	Noise.m_nType = 4;
	Noise.m_pObject = pActor;
	m_pSosed->AddScanTask(0, FScanTask(Noise, 0, true));
	Refresh();
	return true;
}

AControlPoint* UBehHunt::GetNearestPoint()
{
	AControlPoint* pNearest = NULL;
	float fMinDistance = FLT_MAX;
	FVector vLocation = m_pSosed->m_HumanTransform.GetLocation();
	for (AControlPoint* pPoint : m_pSosed->m_ControlPoints)
	{
		if (IsValid(pPoint) && pPoint->m_eState == PS_POINT_NOT_VERIFIED && m_pSosed->CanReachTaskLocation(pPoint->GetActorLocation()))
		{
			FVector vDelta = vLocation - pPoint->GetActorLocation();
			float fDistance = vDelta.Size();
			if (fDistance < fMinDistance && FMath::Abs(vDelta.Z) < 200.0f)
			{
				pNearest = pPoint;
				fMinDistance = fDistance;
			}
		}
	}
	if (!pNearest)
	{
		for (AControlPoint* pPoint : m_pSosed->m_ControlPoints)
		{
			if (pPoint->m_eState == PS_POINT_NOT_VERIFIED)
			{
				float fDistance = (vLocation - pPoint->GetActorLocation()).Size();
				if (fDistance < fMinDistance)
				{
					pNearest = pPoint;
					fMinDistance = fDistance;
				}
			}
		}
	}
	return pNearest;
}

void UBehHunt::Refresh()
{
	m_pSosed->SetSpeed(m_pSosed->m_eHuntSpeed);
	m_pCurrentTask = m_pSosed->StartScanTask(this);
	if (m_pCurrentTask)
	{
		m_nState = 52;
		return;
	}
	m_pTargetControlPoint = GetNearestPoint();
	if (!m_pTargetControlPoint)
	{
		m_eExitCode = SUCCESS_CODE;
		m_pSosed->SetState(ENeighborState::NS_IDLE);
		return;
	}
	m_nState = 37;
	m_nStep = 1;
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_fYaw = 360.0f;
	pMove->m_pTarget = m_pTargetControlPoint;
}

void UBehHunt::ResetControlPoints()
{
	for (AControlPoint* pPoint : m_pSosed->m_ControlPoints)
	{
		pPoint->m_eState = PS_POINT_NOT_VERIFIED;
	}
}
