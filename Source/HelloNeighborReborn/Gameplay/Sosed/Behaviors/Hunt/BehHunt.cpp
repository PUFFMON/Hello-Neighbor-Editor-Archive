// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/ControlPoint.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Parrot.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"

UBehHunt::UBehHunt()
{
	m_pTargetControlPoint = nullptr;
	m_eSubState = SS_NONE;
	m_pCheckActor = nullptr;
	m_pCurrentTask = nullptr;
	m_fTimer = 1.0f;
	SetDebugName(TEXT("BehHunt"));
	SetClassType(EBehaviorClassType::BEH_HUNT);
}

void UBehHunt::OnStart()
{
	Super::OnStart();
	ResetControlPoint();
	Refresh();
}

void UBehHunt::OnTick(float DeltaTime)
{
	if (m_pSosed->GetBehavior() == this)
	{
		m_fTimer -= DeltaTime;
		if (m_fTimer <= 0.0f)
		{
			m_fTimer = 1.0f;
			m_pTargetControlPoint = nullptr;
			m_pCurrentTask = nullptr;
			SetSubState(SS_NONE);
			Refresh();
		}
	}
	else
	{
		m_fTimer = 1.0f;
	}
}

void UBehHunt::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_EXECUTE_TASK)
	{
		if (m_pCurrentTask)
		{
			if (m_pCurrentTask->m_bResetPatrul)
			{
				ResetControlPoint();
			}
			m_pSosed->RemoveTask(m_pCurrentTask);
		}
		m_pCurrentTask = m_pSosed->GeNearTask(this, 400.0f);
		Refresh();
	}
	else if (m_eState == EBehaviorState::BS_PATRUL_ON_CONTROL_POINTS)
	{
		if (m_eSubState == SS_MOVE && eExitCode == EBehaviorExitCode::CODE_OK)
		{
			if (m_pTargetControlPoint)
			{
				m_pSosed->SetActorRotationYaw(m_pTargetControlPoint->GetActorRotation().Yaw);
			}
			CreateBehavior<UBehLookAround>(this);
			SetSubState(SS_LOOKAROUND);
		}
		else if (m_eSubState != SS_NONE)
		{
			if (m_pTargetControlPoint)
			{
				m_pTargetControlPoint->SetState(EControlPointState::PS_POINT_VERIFIED);
			}
			Refresh();
		}
	}
}

bool UBehHunt::OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource)
{
	if (!m_pSosed->IsEyesOpened() && sound.Category != ESoundCategory::FSC_Danger)
	{
		return true;
	}
	const TArray<UNeighborTask*>& Tasks = m_pSosed->GetDeferredTasks(EGroupTask::GROUP_SOUND_FLYOBJECT);
	if (pSource && Tasks.Num() > 0 && Tasks[0]->m_ScanStruct.m_pObject == pSource)
	{
		pSource->SetIgnoreLoopSound(true);
		return true;
	}

	m_pCurrentTask = nullptr;
	m_pSosed->DestroyBehaviorTo(this);

	FScanResult Scan;
	Scan.m_eType = FScanResult::SOUND;
	Scan.m_fValue = 1.0f;
	if (pSource)
	{
		Scan.m_pObject = pSource;
		if (pSource->IsA<AVideoCamera>() || pSource->IsA<AParrot>())
		{
			Scan.m_vPos = location;
		}
		else if (!pSource->IsA<AHandset>())
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
			if (pSource->IsA<AWindow>())
			{
				Scan.m_vPos = location;
			}
		}
	}
	else
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
		Scan.m_vPos = location;
	}
	UNeighborTask* pTask = new UNeighborTask(Scan);
	pTask->m_bResetPatrul = true;
	m_pSosed->InsertTask(EGroupTask::GROUP_SOUND_FLYOBJECT, pTask);
	Refresh();
	return true;
}

bool UBehHunt::OnLook(AFlatActor* pObject)
{
	const TArray<UNeighborTask*>& Tasks = m_pSosed->GetDeferredTasks(EGroupTask::GROUP_SOUND_FLYOBJECT);
	if (Tasks.Num() > 0 && Tasks[0]->m_ScanStruct.m_pObject == pObject)
	{
		return true;
	}
	m_pSosed->DestroyBehaviorTo(this);
	m_pCurrentTask = nullptr;

	FScanResult Scan;
	Scan.m_eType = FScanResult::FLY_OBJECT;
	Scan.m_fValue = 1.0f;
	Scan.m_pObject = pObject;
	Scan.m_vPos = pObject->exData.DropLocation;
	UNeighborTask* pTask = new UNeighborTask(Scan);
	pTask->m_bResetPatrul = true;
	m_pSosed->InsertTask(EGroupTask::GROUP_SOUND_FLYOBJECT, pTask);
	Refresh();
	return true;
}

bool UBehHunt::OnAddNewTask(bool bNeedRunTask)
{
	if (bNeedRunTask)
	{
		Refresh();
	}
	return true;
}

void UBehHunt::Refresh()
{
	m_pSosed->SetSpeed(m_pSosed->m_eHuntSpeed);
	if (!m_pCurrentTask)
	{
		m_pCurrentTask = m_pSosed->CreateTask(this, nullptr);
	}
	if (m_pCurrentTask)
	{
		SetState(EBehaviorState::BS_EXECUTE_TASK);
		return;
	}
	if (MoveToControlPoint())
	{
		return;
	}
	ResetControlPoint();
	MoveToControlPoint();
}

AControlPoint* UBehHunt::GetNearControlPoint() const
{
	AControlPoint* pCP = nullptr;
	float fMinLen = MAX_FLT;
	const FVector vSosedPos = m_pSosed->GetActorLocation();
	for (AControlPoint* Item : m_pSosed->GetHuntControlPoints())
	{
		if (Item->GetState() == EControlPointState::PS_POINT_NOT_VERIFIED)
		{
			const FVector vPos = Item->GetActorLocation();
			const float fLen = FVector::Dist(vPos, vSosedPos);
			if (FMath::Abs(vPos.Z - vSosedPos.Z) < 200.0f && fLen < fMinLen)
			{
				fMinLen = fLen;
				pCP = Item;
			}
		}
	}
	if (pCP)
	{
		return pCP;
	}
	for (AControlPoint* Item : m_pSosed->GetHuntControlPoints())
	{
		if (Item->GetState() == EControlPointState::PS_POINT_NOT_VERIFIED)
		{
			const float fLen = FVector::Dist(Item->GetActorLocation(), vSosedPos);
			if (fLen < fMinLen)
			{
				fMinLen = fLen;
				pCP = Item;
			}
		}
	}
	return pCP;
}

bool UBehHunt::MoveToControlPoint()
{
	m_pTargetControlPoint = GetNearControlPoint();
	if (!m_pTargetControlPoint)
	{
		return false;
	}
	SetState(EBehaviorState::BS_PATRUL_ON_CONTROL_POINTS);
	SetSubState(SS_MOVE);
	CreateBehavior<UBehMove>(this)->FastInit2(m_pTargetControlPoint, 360.0f);
	return true;
}

void UBehHunt::ResetControlPoint()
{
	for (AControlPoint* Item : m_pSosed->GetHuntControlPoints())
	{
		Item->SetState(EControlPointState::PS_POINT_NOT_VERIFIED);
	}
}

void UBehHunt::SetSubState(ESubState eSubState)
{
	m_eSubState = eSubState;
}

void UBehHunt::OnDestroy()
{
	if (m_pSosed->GetState() == ENeighborState::NS_HUNT)
	{
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}
