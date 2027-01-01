#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehTake.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"

UBehTake::UBehTake()
{
	m_strName = TEXT("BehTake");
	m_pObject = NULL;
}

UBehTake* UBehTake::FastInit(AFlatActor* pTargetActor, ESosedSocket socket)
{
	m_pObject = pTargetActor;
	m_eSocket = socket;
	return this;
}

AStand* UBehTake::CheckStand(AFlatActor* pObject)
{
	for (TGameObjectIterator<AStand> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetPrimitiveComponent()->Bounds.GetBox().IsInside(pObject->GetCenter()))
		{
			return *It;
		}
	}
	return NULL;
}

void UBehTake::OnStart()
{
	m_pStand = CheckStand(m_pObject);
	if (m_pStand)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pStand;
		pMove->m_fYaw = 360.0f;
		m_nState = 14;
		return;
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pObject;
	pMove->m_fYaw = 360.0f;
	m_nState = 13;
}

void UBehTake::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 13:
		if (eExitCode == SUCCESS_CODE)
		{
			m_pSosed->TakeObject(m_eSocket, m_pObject);
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		break;
	case 14:
		// at the stand: opened (and on at once to the next step)
		if (eExitCode != SUCCESS_CODE)
		{
			break;
		}
		m_pStand->Open();
		CreateBehavior<UBehWaitChange>(this)->FastInit(m_pStand);
		m_nState = 15;
	case 15:
		// taken, the stand closed
		if (eExitCode != SUCCESS_CODE)
		{
			break;
		}
		m_pSosed->TakeObject(m_eSocket, m_pObject);
		m_pStand->Close();
		CreateBehavior<UBehWaitChange>(this)->FastInit(m_pStand);
		m_nState = 16;
		return;
	case 16:
		m_eExitCode = SUCCESS_CODE;
		return;
	default:
		return;
	}
	m_eExitCode = FAILED_CODE;
}
