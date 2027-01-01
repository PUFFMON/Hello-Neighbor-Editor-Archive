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
	ResetControlPoints();
	Refresh();
}

void UBehHunt::OnTick(float DeltaTime)
{
}

// The tasks changed: something to do at once (what he was doing is not interrupted here: the task is inserted)
bool UBehHunt::OnScanChanged(bool bInterrupt)
{
	if (bInterrupt)
	{
		Refresh();
	}
	return true;
}

// States:
//   37 a control point (m_nStep):
//        1 walking to it: there: turned the way it faces, a look around (2); not reached: checked all the same
//        2 looked around: checked
//      then the next thing to do (Refresh)
//   52 a task (m_pCurrentTask) done, whatever its code: the control points from the start again if the task says
//      so, the task removed, the next thing to do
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
				// at the point: turned the way the point faces, a look around there; checked when it is done (step 2)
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

// A sound heard (awake, or a dangerous one; else nothing): the current task again: its object inspected; else it
// becomes the current task (what he was doing interrupted). The place: made by no one he swears and goes to where he
// heard it; the phone: to the phone; a camera or the parrot: to where he heard it; another object: he swears and goes
// to it (a window: to where he heard it).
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

// An object he sees moved: the current task (what he was doing interrupted), the place where it stood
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
		if (pPoint->m_eState == PS_POINT_NOT_VERIFIED)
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
		ResetControlPoints();
		m_pTargetControlPoint = GetNearestPoint();
		if (!m_pTargetControlPoint)
		{
			return;
		}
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
