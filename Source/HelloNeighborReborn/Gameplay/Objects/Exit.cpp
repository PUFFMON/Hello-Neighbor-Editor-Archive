// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Exit.h"
#include "Gameplay/Scenarios/Scenario.h"

AExit::AExit()
{
}

void AExit::BeginPlay()
{
	Super::BeginPlay();

	bLocked = true;
	UpdateLocked();
}

void AExit::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The first time the door is opened, it closes again and the scenario starts
	if (!IsPartClosed(0) && Scenario)
	{
		CloseAll();
		Scenario->Start();
		Scenario = nullptr;
	}
}
