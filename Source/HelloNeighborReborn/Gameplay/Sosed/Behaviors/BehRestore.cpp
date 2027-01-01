#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehRestore.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Behaviors/BehTake.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehRestore::UBehRestore()
{
	m_strName = TEXT("BehRestore");
	m_pObject = NULL;
}

void UBehRestore::OnStart()
{
	AFlatActor* pObject = m_pObject;
	if (pObject != m_pSosed->GetFlat(ESosedSocket::SS_Hand) && pObject != m_pSosed->GetFlat(ESosedSocket::SS_Belt))
	{
		// not carried: in its place already (to it), else taken first
		if (pObject->TransformReady(0))
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_pTarget = m_pObject;
			pMove->m_fYaw = 360.0f;
			m_nState = 18;
			return;
		}
		CreateBehavior<UBehTake>(this)->FastInit(m_pObject, ESosedSocket::SS_Hand);
		m_nState = 17;
		return;
	}
	// carried: to its place
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	FVector vLocation = m_pObject->GetVariantLocation(0);
	pMove->m_vLocation = FVector(vLocation.X, vLocation.Y, vLocation.Z + 5.0f);
	pMove->m_fYaw = 360.0f;
	m_nState = 18;
}

void UBehRestore::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 17)
	{
		// taken: to its place
		if (eExitCode == SUCCESS_CODE)
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_vLocation = m_pObject->GetVariantLocation(0);
			pMove->m_fYaw = 360.0f;
			m_nState = 18;
			return;
		}
	}
	else
	{
		if (m_nState != 18)
		{
			return;
		}
		// there: set down, the slot's transform applied and saved
		m_pSosed->DoRelease(m_pObject);
		if (eExitCode == SUCCESS_CODE)
		{
			m_pObject->GetHelperComponent()->TransformSet(0, false);
			m_pObject->GetHelperComponent()->TransformSave(0);
			m_eExitCode = SUCCESS_CODE;
			return;
		}
	}
	m_eExitCode = FAILED_CODE;
}
