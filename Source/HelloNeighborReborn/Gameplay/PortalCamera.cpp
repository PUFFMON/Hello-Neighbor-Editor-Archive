#include "HelloNeighborReborn.h"
#include "Gameplay/PortalCamera.h"
#include "Gameplay/PortalWall.h"
#include "Gameplay/Human/Human.h"

APortalCamera::APortalCamera()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APortalCamera::BeginPlay()
{
	Super::BeginPlay();
	m_pHuman = AHuman::FindHuman();
}

void APortalCamera::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_pHuman && Wall && Wall->ToWall)
	{
		SetActorRotation(m_pHuman->GetCameraRotation() + m_DeltaRotation);
		SetActorLocation(Wall->TeleportLocation(m_pHuman->GetCameraLocation()));
	}
}
