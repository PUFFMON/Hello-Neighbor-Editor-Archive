#include "HelloNeighborReborn.h"
#include "Gameplay/Human/HideHumanComponent.h"
#include "Gameplay/Human/Human.h"

UHideHumanComponent::UHideHumanComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
	bDownFirst = true;
	bActual = false;
}

void UHideHumanComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UHideHumanComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

bool UHideHumanComponent::CheckHuman(AHuman* pHuman)
{
	USceneComponent* pRoot = GetOwner()->GetRootComponent();
	const FVector Delta = pHuman->GetActorLocation() - pRoot->Bounds.GetBox().GetCenter();
	if (GetOwner()->GetActorLocation().Z + 20.0f <= pHuman->GetActorLocation().Z - pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight())
	{
		return false;
	}
	if (HideDirection != FRotator::ZeroRotator)
	{
		if ((FVector(Delta.X, Delta.Y, 0.0f).GetSafeNormal() | HideDirection.Vector()) <= 0.75f)
		{
			return false;
		}
	}
	return true;
}

FVector UHideHumanComponent::CalcBodyLocation()
{
	return GetOwner()->GetActorLocation() + GetOwner()->GetActorRotation().RotateVector(LocationDelta);
}
