// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Scenario1.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Exit.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Scenarios/TasksPaper.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Sosed/Traps.h"
#include "Gameplay/World/LogicVolume.h"
#include "HelloNeighborRebornGameMode.h"
#include "HUD/GameplayHUD.h"
#include "HUD/HudWidgets.h"

// Lines on the paper
enum ETutorialTask
{
	TT_PackUp,
	TT_FindThePlace,
	TT_UnpackStuff,
	TT_TurnOnElectricity,
	TT_CheckInside,
	TT_MoveStuffInside,
	TT_TakeANap,
	TT_Count,
};

static bool DoBoundsOverlap(const FBoxSphereBounds& A, const FBoxSphereBounds& B)
{
	return A.GetBox().Intersect(B.GetBox());
}

static void ShowRoot(AActor* Actor, bool bShow)
{
	if (Actor && Actor->GetRootComponent())
	{
		Actor->GetRootComponent()->SetVisibility(bShow);
	}
}

AScenario1::AScenario1()
{
}

void AScenario1::BeginPlay()
{
	Super::BeginPlay();
	State = 0;
	if (AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
	{
		GameMode->OnResetRound.AddUObject(this, &AScenario1::ResetRound);
	}
}

TArray<AWindow*> AScenario1::GetTrapWindows()
{
	TArray<AWindow*> Windows;
	for (AWindow* Window : SosedSearch::GetActors<AWindow>())
	{
		if (ALogicVolume::IsInside(EVolumeType::VT_Traps, SosedSearch::GetCenter(Window)))
		{
			Windows.Add(Window);
		}
	}
	return Windows;
}

void AScenario1::SetBoarded(AWindow* Window, bool bBoarded)
{
	Window->bNoNavLinks = bBoarded;
	UStaticMeshComponent* Boards[3] = { Window->BoardMeshComponent1, Window->BoardMeshComponent2, Window->BoardMeshComponent3 };
	for (UStaticMeshComponent* Board : Boards)
	{
		Board->SetCollisionEnabled(bBoarded ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
		Board->SetVisibility(bBoarded);
	}
}

void AScenario1::StartScenario()
{
	Binocular = nullptr;
	if (!Human || !Sosed)
	{
		return;
	}

	// Nobody gets into the house of the neighbour yet
	for (AWindow* Window : GetTrapWindows())
	{
		SetBoarded(Window, true);
	}
	ATraps* Traps = ATraps::Get();
	for (ADoor* Door : SosedSearch::GetActors<ADoor>())
	{
		if (Traps && !Door->IsA(AExit::StaticClass()) && !Door->Chair && ALogicVolume::IsInside(EVolumeType::VT_Traps, SosedSearch::GetCenter(Door)))
		{
			if (AChair* Chair = GetWorld()->SpawnActor<AChair>(Traps->ChairClass))
			{
				Chair->FlatComponent->Restore = EFlatRestore::FR_Default;
				Chair->SetDoor(Door);
			}
		}
	}

	Bed = nullptr;
	for (ABed* OtherBed : SosedSearch::GetActors<ABed>())
	{
		if (OtherBed->bPlayerBed)
		{
			Bed = OtherBed;
			Bed->bPlayerBed = false;
			break;
		}
	}

	for (AFlatActor* Item : MoveObjects)
	{
		ShowRoot(Item, false);
	}
	SetWeather(3);
	StopSosed(999999.0f);
	Sosed->GetMesh()->SetVisibility(false);

	if (APlayerController* PlayerController = GetPlayerController())
	{
		PlayerController->PlayerCameraManager->UnlockFOV();
		Human->DisableInput(PlayerController);
	}
	ShowCross(false);
	ShowRoot(PlayerCar, false);
	StartMatine(TEXT("Intro"));
	State = 1;
}

void AScenario1::ShowBinacular()
{
	APlayerController* PlayerController = GetPlayerController();
	AGameplayHUD* HUD = PlayerController ? Cast<AGameplayHUD>(PlayerController->GetHUD()) : nullptr;
	if (!HUD || !BinocularTexture)
	{
		return;
	}

	Binocular = new FHudImage();
	Binocular->SetTexture(BinocularTexture);

	// As big as the screen, without stretching it
	const FVector2D Screen = FHudWidget::GetScreenSize();
	const float Scale = FMath::Max(Screen.Y / Binocular->GetHeight(), Screen.X / Binocular->GetWidth());
	Binocular->Scale = FVector2D(Scale, Scale);
	Binocular->CenterOnScreen();
	HUD->Pictures->AddChild(Binocular);
}

void AScenario1::MatineFinished(const FString& Tag)
{
	if (Tag != TEXT("Intro") || !Human)
	{
		return;
	}

	for (AActor* Actor : DestroyObjects)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}
	DestroyObjects.Empty();
	for (AFlatActor* Item : MoveObjects)
	{
		ShowRoot(Item, true);
	}
	ShowRoot(PlayerCar, true);
	if (Sosed)
	{
		Sosed->GetMesh()->SetVisibility(true);
	}

	APlayerController* PlayerController = GetPlayerController();
	if (PlayerController)
	{
		PlayerController->PlayerCameraManager->SetFOV(112.0f);
		PlayerController->SetViewTarget(Human);
	}
	Human->SetActorLocation(FVector(877.7f, 5509.5f, 190.1f));
	if (PlayerController)
	{
		PlayerController->SetControlRotation(FRotator::ZeroRotator);
	}
	ShowCross(true);

	if (Binocular)
	{
		if (Binocular->Parent)
		{
			Binocular->Parent->RemoveChild(Binocular);
		}
		delete Binocular;
		Binocular = nullptr;
	}

	Blend = 0.0f;
	Paper = GetWorld()->SpawnActor<ATasksPaper>(TasksPaperClass);
	if (Paper)
	{
		Paper->GetRootComponent()->SetMobility(EComponentMobility::Movable);
		Paper->SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));
		for (int32 Task = 0; Task < TT_Count; ++Task)
		{
			Paper->SetTask(Task, Task <= TT_UnpackStuff);
		}
	}
	State = 2;
}

void AScenario1::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Human)
	{
		return;
	}

	if (State == 2)
	{
		TickPaper(DeltaSeconds);
	}
	else if (State == 3)
	{
		TickTasks();
	}
}

void AScenario1::TickPaper(float DeltaSeconds)
{
	Blend = FMath::Min(Blend + DeltaSeconds * 2.0f, 1.0f);

	// Flies from the player to the place he looks at
	const FVector Eyes = Human->GetActorLocation() + FVector(0.0f, 0.0f, Human->BaseEyeHeight);
	const FVector End = Eyes + Human->GetControlRotation().Vector() * 1000.0f;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Human);
	FHitResult Hit;
	if (Paper && GetWorld()->LineTraceSingleByChannel(Hit, Eyes, End, ECC_PhysicsBody, Params))
	{
		const FVector From = Human->GetActorLocation();
		const FVector To = Hit.Location + (From - Hit.Location).GetSafeNormal() * 10.0f;
		Paper->SetActorLocation(FMath::Lerp(From, To, Blend));
	}

	if (Blend >= 1.0f)
	{
		Human->EnableInput(GetPlayerController());
		bSwitched = false;
		bMoved = false;
		State = 3;
	}
}

void AScenario1::TickTasks()
{
	if (Switcher)
	{
		bSwitched = Switcher->ElectricComponent->bLocalElectricity;
	}
	if (ViewHouseZone && !bHouseViewed && DoBoundsOverlap(Human->GetCapsuleComponent()->Bounds, ViewHouseZone->GetRootComponent()->Bounds))
	{
		bHouseViewed = true;
	}

	bMoved = true;
	if (MoveObjectsZone)
	{
		int32 Count = 0;
		for (const AFlatActor* Item : MoveObjects)
		{
			if (Item && DoBoundsOverlap(Item->GetRootComponent()->Bounds, MoveObjectsZone->GetRootComponent()->Bounds))
			{
				++Count;
			}
		}
		bMoved = Count >= 3;
	}

	if (Paper)
	{
		Paper->SetTask(TT_TurnOnElectricity, bSwitched);
		Paper->SetTask(TT_CheckInside, bHouseViewed);
		Paper->SetTask(TT_MoveStuffInside, bMoved);
	}

	if (bSwitched && bHouseViewed && bMoved)
	{
		State = 4;
		if (Bed)
		{
			Bed->bPlayerBed = true;
		}
		OnActiveTutorialBed();
	}
}

void AScenario1::ResetRound()
{
	if (State != 4)
	{
		return;
	}

	if (Paper)
	{
		Paper->Destroy();
		Paper = nullptr;
	}
	State = 0;
	for (AWindow* Window : GetTrapWindows())
	{
		SetBoarded(Window, false);
	}
	for (AActor* Actor : DestroyFinishObjects)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}
	OnSlipBed();
}
