// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioDream2.h"
#include "HelloNeighborRebornGameMode.h"

void AScenarioDream2::StartScenario()
{
	SetWeather(3);
	StopSosed(99999.0f);
	StartMatine(TEXT("DreamCity"));
	ShowCross(false);
	if (APlayerController* PlayerController = GetPlayerController())
	{
		PlayerController->PlayerCameraManager->UnlockFOV();
	}
}

void AScenarioDream2::MatineFinished(const FString& Tag)
{
	if (Tag == TEXT("DreamCity"))
	{
		ShowCross(true);
		if (AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
		{
			GameMode->NextRound();
		}
	}
}
