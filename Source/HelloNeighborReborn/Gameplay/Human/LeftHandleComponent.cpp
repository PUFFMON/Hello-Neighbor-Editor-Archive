#include "HelloNeighborReborn.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Components/CapsuleComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ULeftHandleComponent::ULeftHandleComponent()
{
	bWantsInitializeComponent = true;
	PrimaryComponentTick.bCanEverTick = true;
	m_pTarget = NULL;
	m_nState = 0;
	KeepHeight = -20.0f;
}

void ULeftHandleComponent::InitializeComponent()
{
	Super::InitializeComponent();
	pHuman = Cast<AHuman>(GetOwner());
	check(pHuman != NULL);
}

void ULeftHandleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// the dropped objects stop being ignored by the capsule after their time
	TArray<TDoubleLinkedList<FLeftHandleIgnore>::TDoubleLinkedListNode*> Removed;
	for (TDoubleLinkedList<FLeftHandleIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreActors.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		pNode->GetValue().fTime -= DeltaTime;
		if (pNode->GetValue().fTime <= 0.0f)
		{
			Removed.Add(pNode);
			pHuman->GetCapsuleComponent()->MoveIgnoreActors.Remove(pNode->GetValue().pActor);
		}
	}
	for (int32 i = 0; i < Removed.Num(); i++)
	{
		m_IgnoreActors.RemoveNode(Removed[i]);
	}
	// (its result is not used)
	pHuman->GetMovementComponent()->IsFalling();
	if (m_nState == 1)
	{
		// flies to under the hand at 2000
		FBox Box = Cast<UPrimitiveComponent>(m_pTarget->GetRootComponent())->Bounds.GetBox();
		FBox LocalBox(Box.GetCenter() - Box.GetExtent() - m_pTarget->GetActorLocation(), Box.GetCenter() + Box.GetExtent() - m_pTarget->GetActorLocation());
		FVector vEyes;
		FRotator rEyes;
		pHuman->Controller->GetActorEyesViewPoint(vEyes, rEyes);
		FVector vTarget = vEyes - pHuman->Controller->GetActorUpVector() * pHuman->PassiveDistance * 0.64f - LocalBox.GetCenter();
		float fStep = DeltaTime * 2000.0f;
		FVector vDelta = vTarget - m_pTarget->GetActorLocation();
		if (vDelta.Size() <= fStep)
		{
			m_pTarget->SetActorLocation(vTarget);
			m_fHeight = 0.0f;
			m_nState = 2;
			m_fDown = pHuman->PassiveDistance * 0.32f;
			return;
		}
		m_pTarget->SetActorLocation(m_pTarget->GetActorLocation() + vDelta.GetSafeNormal() * fStep);
	}
	else if (m_nState >= 2 && m_nState <= 6)
	{
		// held in front of the view, turning with it (the pitch eased beyond 30 degrees)
		FVector vEyes;
		FRotator rEyes;
		pHuman->Controller->GetActorEyesViewPoint(vEyes, rEyes);
		if (rEyes.Pitch > 180.0f)
		{
			if (rEyes.Pitch < 330.0f)
			{
				rEyes.Pitch = 330.0f - FMath::Pow(330.0f - rEyes.Pitch, 0.85f);
			}
		}
		else if (rEyes.Pitch > 30.0f)
		{
			rEyes.Pitch = FMath::Pow(rEyes.Pitch - 30.0f, 0.85f) + 30.0f;
		}
		m_pTarget->SetActorRotation((rEyes.Quaternion() * m_pTarget->FlatComponent->Handle.Rotation.Quaternion()).Rotator());
		FBox Box = Cast<UPrimitiveComponent>(m_pTarget->GetRootComponent())->Bounds.GetBox();
		FBox LocalBox(Box.GetCenter() - Box.GetExtent() - m_pTarget->GetActorLocation(), Box.GetCenter() + Box.GetExtent() - m_pTarget->GetActorLocation());
		float fHeight = FMath::Sin(m_fSway) * 2.0f + (KeepHeight - LocalBox.Max.Z) + FMath::Sin(m_fBouncePhase) * m_fBounceHeight + m_fHeight;
		FVector vHold = vEyes + rEyes.Vector() * pHuman->PassiveDistance + rEyes.RotateVector(m_pTarget->FlatComponent->Handle.Location) + pHuman->Controller->GetActorUpVector() * fHeight;
		if (m_nState == 2)
		{
			// rises into the hand at 800
			if (m_fDown <= DeltaTime * 800.0f)
			{
				m_pTarget->SetActorLocation(vHold);
				m_fBouncePhase = 0.0f;
				m_fBounceHeight = 20.0f;
				m_nState = 3;
				return;
			}
			m_fDown -= DeltaTime * 800.0f;
			m_pTarget->SetActorLocation(vHold - pHuman->Controller->GetActorUpVector() * m_fDown);
		}
		else if (m_nState == 3)
		{
			// bounces 3 times a second, 80 a second less high
			float fStep = DeltaTime * 80.0f;
			m_fBouncePhase += DeltaTime * 18.849556f;
			if (m_fBounceHeight > fStep)
			{
				m_fBounceHeight -= fStep;
			}
			else
			{
				m_fBouncePhase = 0.0f;
				m_fBounceHeight = 0.0f;
				m_nState = 4;
			}
			m_pTarget->SetActorLocation(vHold);
		}
		else if (m_nState == 4)
		{
			m_pTarget->SetActorLocation(vHold);
		}
		else
		{
			// goes down out of the view (200 a second), then into the inventory (400 a second)
			float fStep = (m_nState == 5 ? 200.0f : 400.0f) * DeltaTime;
			if (FMath::Abs(m_fDown) <= fStep)
			{
				m_pTarget->SetActorLocation(vHold);
				if (m_nState == 5)
				{
					m_fDown = pHuman->PassiveDistance * -0.64f - m_fHeight;
					m_nState = 6;
					m_fHeight = pHuman->PassiveDistance * -0.64f;
				}
				else
				{
					pHuman->InventoryComponent->Add(m_pTarget, m_nSlot);
					m_pTarget = NULL;
					m_nState = 0;
				}
				return;
			}
			if (m_fDown >= 0.0f)
			{
				fStep = -fStep;
			}
			m_fDown += fStep;
			m_pTarget->SetActorLocation(vHold - pHuman->Controller->GetActorUpVector() * m_fDown);
		}
	}
}

void ULeftHandleComponent::HangTo(AFlatActor* pActor, bool bInstant)
{
	Drop(false, -1);
	m_pTarget = pActor;
	// held, the capsule ignores it (not just for a moment)
	for (TDoubleLinkedList<FLeftHandleIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreActors.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pActor == pActor)
		{
			m_IgnoreActors.RemoveNode(pNode);
			break;
		}
	}
	m_pTarget->FlatComponent->SetMode(EFlatMode::FM_HumanHand);
	pHuman->GetCapsuleComponent()->MoveIgnoreActors.AddUnique(m_pTarget);
	if (!bInstant)
	{
		m_nState = 1;
		m_fSway = 0.0f;
	}
	else
	{
		m_nState = 4;
	}
	m_pTarget->OnTakeLeftHandle();
}

void ULeftHandleComponent::Drop(bool bInventory, int32 Slot)
{
	if (!m_pTarget)
	{
		return;
	}
	if (bInventory)
	{
		m_nState = 5;
		m_fHeight = 5.0f;
		m_fDown = 5.0f;
		m_nSlot = Slot;
		return;
	}
	// upright and still, in front of the player
	m_pTarget->SetActorRotation(FRotator(0.0f, m_pTarget->GetActorRotation().Yaw, 0.0f));
	m_pTarget->GetPrimitiveComponent()->UpdateBounds();
	m_pTarget->GetPrimitiveComponent()->SetPhysicsLinearVelocity(FVector::ZeroVector);
	FVector vEyes;
	FRotator rEyes;
	pHuman->Controller->GetActorEyesViewPoint(vEyes, rEyes);
	if (rEyes.Pitch > 180.0f && rEyes.Pitch < 300.0f)
	{
		rEyes.Pitch = 300.0f;
	}
	FHitResult Hit;
	FVector vOrigin, vExtent;
	m_pTarget->GetActorBounds(true, vOrigin, vExtent);
	vOrigin -= m_pTarget->GetTargetLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pTarget);
	Params.AddIgnoredActor(pHuman);
	FVector vLocation;
	// against what is aimed at within ActiveDistance: on it (or under it), else beside it
	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, vEyes, vEyes + rEyes.Vector() * pHuman->ActiveDistance, ECC_PhysicsBody, Params);
	if (bHit && (Hit.ImpactNormal | FVector(0.0f, 0.0f, 1.0f)) > 0.75f)
	{
		vLocation = Hit.ImpactPoint - vOrigin;
		vLocation.Z += (Hit.ImpactNormal.Z > 0.0f ? 1.0f : -1.0f) * vExtent.Z;
		vLocation.Z += 1.0f;
	}
	else if (bHit && FMath::Abs(Hit.ImpactNormal | FVector(0.0f, 1.0f, 0.0f)) > 0.75f)
	{
		vLocation = Hit.ImpactPoint - vOrigin;
		vLocation.Y += (Hit.ImpactNormal.Y > 0.0f ? 1.0f : -1.0f) * vExtent.Y;
		vLocation.Z += 1.0f;
	}
	else if (bHit && FMath::Abs(Hit.ImpactNormal | FVector(1.0f, 0.0f, 0.0f)) > 0.75f)
	{
		vLocation = Hit.ImpactPoint - vOrigin;
		vLocation.X += (Hit.ImpactNormal.X > 0.0f ? 1.0f : -1.0f) * vExtent.X;
		vLocation.Z += 1.0f;
	}
	else if (GetWorld()->LineTraceSingleByChannel(Hit, vEyes, vEyes + rEyes.Vector() * pHuman->PassiveDistance, ECC_PhysicsBody, Params))
	{
		// in front of what is within PassiveDistance
		float fRadius = m_pTarget->GetPrimitiveComponent()->Bounds.GetBox().GetExtent().Size2D();
		vLocation = Hit.Location - rEyes.Vector() - fRadius;
	}
	else
	{
		vLocation = vEyes + rEyes.Vector() * pHuman->PassiveDistance;
	}
	m_pTarget->SetActorLocation(vLocation);
	m_pTarget->FlatComponent->m_ePendingMode = EFlatMode::FM_Free;
	m_pTarget->FlatComponent->m_fPendingModeTime = 0.05f;
	m_nState = 0;
	// the capsule ignores it for a moment more
	bool bIgnored = false;
	for (TDoubleLinkedList<FLeftHandleIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreActors.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pActor == m_pTarget)
		{
			pNode->GetValue().fTime = 0.05f;
			bIgnored = true;
			break;
		}
	}
	if (!bIgnored)
	{
		FLeftHandleIgnore Ignore;
		Ignore.pActor = m_pTarget;
		Ignore.fTime = 0.05f;
		m_IgnoreActors.AddTail(Ignore);
	}
	m_pTarget = NULL;
}

AFlatActor* ULeftHandleComponent::GetTarget()
{
	return m_pTarget;
}
