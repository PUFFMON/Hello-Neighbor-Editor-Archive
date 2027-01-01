// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PortalCamera.h"
#include "Gameplay/PortalWall.h"
#include "Gameplay/Human/Human.h"

APortalCamera::APortalCamera()
{
	PrimaryActorTick.bCanEverTick = true;
	Wall = nullptr;
	startRotation = FRotator::ZeroRotator;
	pHuman = nullptr;
}

void APortalCamera::BeginPlay()
{
	Super::BeginPlay();
	pHuman = AHuman::FindHuman();
}

void APortalCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (pHuman && Wall && Wall->ToWall)
	{
		SetActorRotation(pHuman->GetCameraRotation() + startRotation);
		SetActorLocation(Wall->Teleport(pHuman->GetCameraPosition()));
	}
}

void APortalCamera::SetStartRotation(const FRotator& rotator)
{
	startRotation = rotator;
}
