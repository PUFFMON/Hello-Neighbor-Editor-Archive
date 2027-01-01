#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehElevator.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

UBehElevator::UBehElevator()
{
	m_strName = TEXT("Elevator");
}

UBehElevator* UBehElevator::FastInit(const FVector& Location)
{
	m_vLocation = Location;
	return this;
}

void UBehElevator::OnStart()
{
	m_pElevator = CheckElevator();
	if (m_pElevator)
	{
		m_nState = 6;
		return;
	}
	m_nState = 0;
	m_vStart = m_pSosed->GetActorLocation();
}

void UBehElevator::OnTick(float DeltaTime)
{
	switch (m_nState)
	{
	case 0:
		{
			if (!GetChildBehavior()->IsReleased())
			{
				return;
			}
			// at the call button: the elevator called (when it stands and has electricity), turned to its doors
			ACaller* pCaller = FindCaller(m_pSosed->GetActorLocation());
			if (pCaller->Elevator->IsMoving() || !pCaller->Elevator->GetElectricComponent()->IsElectricity())
			{
				m_eExitCode = FAILED_CODE;
				return;
			}
			pCaller->GetActionComponent()->MakeAction(m_pSosed, NULL);
			m_pOutDoors = FindDoors(m_pSosed->GetActorLocation());
			m_pElevator = pCaller->Elevator;
			m_pSosed->SetAngle((m_pOutDoors->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
			m_nState = 1;
		}
		return;
	case 1:
		if (!GetChildBehavior()->IsReleased())
		{
			return;
		}
		m_nState = 2;
		return;
	case 2:
		// waits while the elevator comes or the doors open; open: in
		if (m_pElevator->GetElectricComponent()->IsElectricity() && (m_pElevator->IsMoving() || m_pOutDoors->IsOpening() || m_pOutDoors->IsOpen()))
		{
			if (!m_pOutDoors->IsOpen())
			{
				return;
			}
			// (the center of the cabin, not used)
			m_pElevator->GetActorRotation().RotateVector(m_pElevator->LiftCenter);
			m_nState = 4;
			return;
		}
		m_eExitCode = FAILED_CODE;
		return;
	case 4:
		// in the cabin: sent to the floor of the call button nearest to the location
		if (m_pElevator->IsMoving())
		{
			if (CheckElevator() == m_pElevator)
			{
				m_nState = 6;
				return;
			}
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_pElevator->Call(FindCaller(m_vLocation)->Floor);
		m_nState = 6;
		return;
	case 6:
		// riding: kept on the cabin's floor
		{
			FVector vLocation = m_pSosed->GetActorLocation();
			vLocation.Z = m_pElevator->GetPrimitiveComponent()->Bounds.GetBox().Min.Z + m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			m_pSosed->SetActorLocation(vLocation);
		}
		if (m_pElevator->IsFinished())
		{
			m_nState = 7;
		}
		return;
	case 7:
		{
			// arrived: the doors of this floor
			AOutDoors* pDoors = FindDoors(m_pSosed->GetActorLocation());
			if (pDoors->IsClosed() || pDoors->IsClosing())
			{
				m_pElevator = CheckElevator();
				if (!m_pElevator)
				{
					m_eExitCode = FAILED_CODE;
					return;
				}
				m_nState = 6;
				return;
			}
			if (!pDoors->IsOpen())
			{
				return;
			}
			m_nState = pDoors == FindDoors(m_vLocation) ? 8 : 9;
		}
		return;
	case 8:
	case 9:
		// back to riding when the elevator moves on with him; else done: the location's floor or not
		if (m_pElevator->IsMoving() && CheckElevator() == m_pElevator)
		{
			m_nState = 6;
			return;
		}
		if (!GetChildBehavior()->IsReleased())
		{
			return;
		}
		Finish(m_nState == 8 ? SUCCESS_CODE : FAILED_CODE);
		return;
	}
}

AElevator* UBehElevator::CheckElevator()
{
	for (TGameObjectIterator<AElevator> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetPrimitiveComponent()->Bounds.GetBox().IsInside(m_pSosed->GetActorLocation()))
		{
			return *It;
		}
	}
	return NULL;
}

ACaller* UBehElevator::FindCaller(const FVector& vLocation)
{
	ACaller* pNearest = NULL;
	float fNearest = 0.0f;
	for (TGameObjectIterator<ACaller> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			float fDistance = (vLocation - It->GetPrimitiveComponent()->Bounds.GetBox().GetCenter()).Size();
			if (!pNearest || fDistance < fNearest)
			{
				pNearest = *It;
				fNearest = fDistance;
			}
		}
	}
	return pNearest;
}

AOutDoors* UBehElevator::FindDoors(const FVector& vLocation)
{
	AOutDoors* pNearest = NULL;
	float fNearest = 0.0f;
	for (TGameObjectIterator<AOutDoors> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			float fDistance = (vLocation - It->GetPrimitiveComponent()->Bounds.GetBox().GetCenter()).Size();
			if (!pNearest || fDistance < fNearest)
			{
				pNearest = *It;
				fNearest = fDistance;
			}
		}
	}
	return pNearest;
}
