// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/HideHumanComponent.h"

UHideHumanComponent::UHideHumanComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bDownFirst = true;
	bActual = true;
}

void UHideHumanComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UHideHumanComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

FVector UHideHumanComponent::CalcLocation()
{
	return GetOwner()->GetActorLocation() + GetOwner()->GetActorRotation().RotateVector(LocationDelta);
}

bool UHideHumanComponent::CheckOpportunity(ACharacter* pCharacter)
{
	const FVector CharacterLocation = pCharacter->GetActorLocation();
	const FVector OwnerLocation = GetOwner()->GetActorLocation();
	const float Feet = CharacterLocation.Z - pCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	if (Feet >= OwnerLocation.Z + 20.0f)
	{
		return false;
	}
	if (HideDirection == FRotator::ZeroRotator)
	{
		return true;
	}
	const FVector Direction = (CharacterLocation - OwnerLocation).GetSafeNormal2D();
	return (Direction | (GetOwner()->GetActorRotation() + HideDirection).Vector()) > 0.75f;
}
