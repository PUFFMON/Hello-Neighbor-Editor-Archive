// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Scenario.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/World/Weather.h"
#include "HUD/GameplayHUD.h"
#include "HUD/HudWidgets.h"

AScenario::AScenario()
{
	PrimaryActorTick.bCanEverTick = true;
	DreamIndex = -1;
}

void AScenario::BeginPlay()
{
	Super::BeginPlay();
	Human = AHuman::Get();
	Sosed = ASosed::Get();
}

void AScenario::MatineFinished(const FString& Tag)
{
}

void AScenario::StartScenario()
{
}

void AScenario::OnFinishMatine(FString tag)
{
	MatineFinished(tag);
}

void AScenario::Start()
{
	StartScenario();
}

APlayerController* AScenario::GetPlayerController() const
{
	return Human ? Cast<APlayerController>(Human->GetController()) : nullptr;
}

void AScenario::ShowCross(bool bShow) const
{
	APlayerController* PlayerController = GetPlayerController();
	AGameplayHUD* HUD = PlayerController ? Cast<AGameplayHUD>(PlayerController->GetHUD()) : nullptr;
	if (HUD)
	{
		HUD->Cross->bVisible = bShow;
	}
}

void AScenario::StopSosed(float Time) const
{
	if (Sosed)
	{
		Sosed->RootTask->Set(new FWaitTask(Sosed, Time));
	}
}

void AScenario::SetWeather(int32 Number)
{
	if (AWeather* Weather = FindFirstActor<AWeather>())
	{
		Weather->Set(Number);
	}
}
