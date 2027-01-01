// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehElevator.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

// The original never sets m_pSubBehavior but still asks it whether it has finished. Here a missing one counts as finished.
static bool IsSubBehaviorRunning(const UBehavior* pSubBehavior)
{
	return pSubBehavior && !pSubBehavior->IsReleased();
}

UBehElevator::UBehElevator()
{
	SetDebugName(TEXT("Elevator"));
}

UBehElevator* UBehElevator::FastInit(const FVector& _tgrLocation)
{
	tgrLocation = _tgrLocation;
	return this;
}

void UBehElevator::OnStart()
{
	pElevator = CheckInElevator();
	if (pElevator)
	{
		state = ES_MOVE;
	}
	else
	{
		state = ES_CALLER;
		srcLocation = m_pSosed->GetActorLocation();
	}
}

void UBehElevator::OnTick(float DeltaTime)
{
	switch (state)
	{
	case ES_CALLER:
	{
		if (IsSubBehaviorRunning(m_pSubBehavior))
		{
			return;
		}
		ACaller* pCaller = FindCaller(m_pSosed->GetActorLocation());
		if (!pCaller || pCaller->Elevator->IsMoving() || !pCaller->Elevator->GetElectricComponent()->IsElectricityExists())
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		pCaller->OnAction(m_pSosed, nullptr);
		pWaitDoors = FindOutDoors(m_pSosed->GetActorLocation());
		pElevator = pCaller->Elevator;
		if (pWaitDoors)
		{
			const FVector vDir = (pWaitDoors->GetPrimitiveComponent()->Bounds.Origin - m_pSosed->GetActorLocation()).GetSafeNormal2D();
			m_pSosed->SetActorRotationYaw(vDir.Rotation().Yaw);
		}
		state = ES_RETURN;
		break;
	}
	case ES_RETURN:
		if (!IsSubBehaviorRunning(m_pSubBehavior))
		{
			state = ES_WAIT;
		}
		break;
	case ES_WAIT:
		if (!pWaitDoors || !pElevator->GetElectricComponent()->IsElectricityExists() || (!pElevator->IsMoving() && !pWaitDoors->IsOpening() && !pWaitDoors->IsOpened()))
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		else if (pWaitDoors->IsOpened())
		{
			state = ES_ELEVATOR;
		}
		break;
	case ES_ELEVATOR:
		if (pElevator->IsMoving())
		{
			if (CheckInElevator() != pElevator)
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
				return;
			}
		}
		else if (ACaller* pTargetCaller = FindCaller(tgrLocation))
		{
			pElevator->Call(pTargetCaller->Floor);
		}
		state = ES_MOVE;
		break;
	case ES_MOVE:
	{
		FVector location = m_pSosed->GetActorLocation();
		const FBoxSphereBounds& Bounds = pElevator->GetPrimitiveComponent()->Bounds;
		location.Z = Bounds.Origin.Z - Bounds.BoxExtent.Z + m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		m_pSosed->SetActorLocation(location);
		if (pElevator->IsFloored())
		{
			state = ES_WAIT2;
		}
		break;
	}
	case ES_WAIT2:
	{
		AOutDoors* pOutDoors = FindOutDoors(m_pSosed->GetActorLocation());
		if (!pOutDoors || pOutDoors->IsClosed() || pOutDoors->IsClosing())
		{
			if (CheckInElevator())
			{
				state = ES_MOVE;
			}
			else
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
			}
		}
		else if (pOutDoors->IsOpened())
		{
			state = pOutDoors == FindOutDoors(tgrLocation) ? ES_OUT_GOOD : ES_OUT_BAD;
		}
		break;
	}
	case ES_OUT_GOOD:
	case ES_OUT_BAD:
		if (pElevator->IsMoving() && CheckInElevator() == pElevator)
		{
			state = ES_MOVE;
		}
		else if (!IsSubBehaviorRunning(m_pSubBehavior))
		{
			Finish(state == ES_OUT_GOOD ? EBehaviorExitCode::CODE_OK : EBehaviorExitCode::CODE_FAILED);
		}
		break;
	default:
		break;
	}
}

ACaller* UBehElevator::FindCaller(const FVector& location)
{
	float bestDistance = 0.0f;
	ACaller* pBestCaller = nullptr;
	for (TObjectIterator<ACaller> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			const float tmpDistance = FVector::Dist(location, it->GetPrimitiveComponent()->Bounds.Origin);
			if (!pBestCaller || tmpDistance < bestDistance)
			{
				bestDistance = tmpDistance;
				pBestCaller = *it;
			}
		}
	}
	return pBestCaller;
}

AOutDoors* UBehElevator::FindOutDoors(const FVector& location)
{
	float bestDistance = 0.0f;
	AOutDoors* pBestDoors = nullptr;
	for (TObjectIterator<AOutDoors> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			const float tmpDistance = FVector::Dist(location, it->GetPrimitiveComponent()->Bounds.Origin);
			if (!pBestDoors || tmpDistance < bestDistance)
			{
				bestDistance = tmpDistance;
				pBestDoors = *it;
			}
		}
	}
	return pBestDoors;
}

AElevator* UBehElevator::CheckInElevator()
{
	for (TObjectIterator<AElevator> it; it; ++it)
	{
		if (it->IsActorInitialized() && it->GetPrimitiveComponent()->Bounds.GetBox().IsInside(m_pSosed->GetActorLocation()))
		{
			return *it;
		}
	}
	return nullptr;
}
