// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioEnding.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/World/Music.h"

AScenarioEnding::AScenarioEnding()
{
}

void AScenarioEnding::BeginPlay()
{
	Super::BeginPlay();
	State = 0;
}

void AScenarioEnding::StartScenario()
{
	APlayerController* PlayerController = GetPlayerController();
	if (!PlayerController)
	{
		return;
	}

	ToLocation = FVector(1034.2f, 1105.3f, 329.6f);
	ToRotation = FRotator(-13.0f, -88.0f, 0.0f);
	FromLocation = Human->GetActorLocation() + FVector(0.0f, 0.0f, Human->BaseEyeHeight);
	FromRotation = Human->GetControlRotation();
	State = 1;

	Human->GetCharacterMovement()->Deactivate();
	ShowCross(false);
	PlayerController->PlayerCameraManager->UnlockFOV();
	Human->DisableInput(PlayerController);
	if (AFlatActor* Item = Human->LeftHandleComponent->Item)
	{
		Human->LeftHandleComponent->Release(false, -1);
		Item->FlatComponent->SetMode(EFlatMode::FM_Delete);
	}
	if (AMusic* Music = FindFirstActor<AMusic>())
	{
		Music->StartEnding();
	}
	StopSosed(99999.0f);
}

void AScenarioEnding::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (State != 1)
	{
		return;
	}

	Blend = FMath::Min(Blend + DeltaSeconds * 2.0f, 1.0f);
	if (APlayerController* PlayerController = GetPlayerController())
	{
		PlayerController->SetControlRotation(FMath::Lerp(FromRotation, ToRotation, Blend));
	}
	Human->SetActorLocation(FMath::Lerp(FromLocation, ToLocation, Blend) - FVector(0.0f, 0.0f, Human->BaseEyeHeight));

	if (Blend >= 1.0f)
	{
		State = 2;
		StartMatine(TEXT("Ending"));

		// The original destroys him here. But the traps, the inventory and others still use him,
		// and that crashes as soon as the garbage collection runs during the cutscene.
		Human->DetachFromControllerPendingDestroy();
		Human->SetActorHiddenInGame(true);
		Human->SetActorEnableCollision(false);
		Human->SetActorTickEnabled(false);
		Human->GetCharacterMovement()->SetComponentTickEnabled(false);

		for (AActor* Actor : RemoveObjects)
		{
			if (Actor)
			{
				Actor->Destroy();
			}
		}
	}
}

void AScenarioEnding::MatineFinished(const FString& Tag)
{
	if (Tag == TEXT("Ending"))
	{
		UGameplayStatics::OpenLevel(this, TEXT("Mainmenu"));
	}
}
