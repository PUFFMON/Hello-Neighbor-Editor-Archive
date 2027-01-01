// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Human/Human.h"

ACupboard::ACupboard()
{
}

void ACupboard::BeginPlay()
{
	Super::BeginPlay();

	Human = nullptr;
}

void ACupboard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Standing inside and all doors closed: hidden
	if (Human && Human->Mode == HM_Walk && IsInside(Human->GetActorLocation()) && AreAllClosed())
	{
		Human->HideInCupboard(this);
	}
}

void ACupboard::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	Super::OnAction(User, HitComponent);

	Human = Cast<AHuman>(User);

	// Opening a door lets the hiding player out
	if (!AreAllClosed())
	{
		AHuman* Player = AHuman::Get();
		if (Player && Player->Mode == HM_Cupboard)
		{
			Player->LeaveMode();
		}
	}
}
