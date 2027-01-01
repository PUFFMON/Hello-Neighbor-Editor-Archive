// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/FlashlightComponent.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/ForkSegment.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/World/LogicVolume.h"
#include "HelloNeighborRebornGameMode.h"
#include "HUD/GameplayHUD.h"
#include "HUD/HudWidgets.h"
#include "Landscape.h"
#include "UMG/Inventory.h"

AHuman::AHuman()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Human"));

	FlashlightComponent = CreateDefaultSubobject<UFlashlightComponent>(TEXT("FlashlightComponent"));
	FlashlightComponent->AttachTo(RootComponent);
	FlashlightComponent->bAbsoluteRotation = true;
	FlashlightComponent->SetVisibility(false);

	LeftHandleComponent = CreateDefaultSubobject<ULeftHandleComponent>(TEXT("LeftHandleComponent"));

	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
	PassiveDistance = 170.0f;
	ActiveDistance = 220.0f;

	FlashlightComponent->SetCastShadows(false);
}

AHuman* AHuman::Get()
{
	return FindFirstActor<AHuman>();
}

void AHuman::BeginPlay()
{
	Super::BeginPlay();

	EyePostProcessVolume = FindFirstActor<APostProcessVolume>();
	if (EyePostProcessVolume)
	{
		PostProcessMaterialDynamic = UMaterialInstanceDynamic::Create(PostProcessMaterial, nullptr);
	}

	Unknown_584 = -1;
	bDropPressed = false;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	GameplayHUD = PlayerController ? Cast<AGameplayHUD>(PlayerController->GetHUD()) : nullptr;
	if (GameplayHUD && GameplayHUD->InventoryPage->bVisible)
	{
		// The page with the four slots is never shown in this version
		GameplayHUD->InventoryPage->GrowState = 0;
		GameplayHUD->InventoryPage->GrowSlot = -1;
		GameplayHUD->InventoryPage->bVisible = false;
	}

	bCrouched = 0;
	StandHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	delete BananaSlip;
	BananaSlip = nullptr;
	DefaultEyeHeight = BaseEyeHeight;
	Mode = HM_Walk;
	ResetRound();

	AHelloNeighborRebornGameMode* GameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode)
	{
		GameMode->OnResetRound.AddUObject(this, &AHuman::ResetRound);
	}
}

void AHuman::ResetRound()
{
	if (Mode == HM_Caught)
	{
		// He takes everything away from you
		UInventory* Inventory = UInventory::Instance;
		for (int32 Slot = 0; Inventory && Slot < Inventory->Items.Num(); ++Slot)
		{
			AFlatActor* Item = Inventory->Items[Slot];
			if (Item)
			{
				Inventory->RemoveItem(Item);
				Item->FlatComponent->Mode = EFlatMode::FM_Free;
			}
		}
		LeftHandleComponent->Release();
	}

	APlayerStart* PlayerStart = FindFirstActor<APlayerStart>();
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerStart)
	{
		SetActorLocation(PlayerStart->GetActorLocation());
		SetActorRotation(PlayerStart->GetActorRotation());
		if (PlayerController)
		{
			PlayerController->SetControlRotation(PlayerStart->GetActorRotation());
		}
	}

	if (PostProcessMaterialDynamic)
	{
		PostProcessMaterialDynamic->SetScalarParameterValue(TEXT("Light"), 1.0f);
	}

	LeaveMode();

	if (PlayerController)
	{
		PlayerController->PlayerCameraManager->SetFOV(112.0f);
		PlayerController->SetViewTarget(this);
	}

	bShake = 0;
	bWantRun = false;
	bEyeEffectReached = true;
	bEyeEffect = 0;
	// The original needs a post process volume in the level; here it also runs without one
	if (EyePostProcessVolume)
	{
		EyePostProcessVolume->Settings.DepthOfFieldFocalDistance = 0.0f;
		EyePostProcessVolume->Settings.DepthOfFieldScale = 0.0f;
		EyePostProcessVolume->Settings.ColorGamma = FVector(1.0f, 1.0f, 1.0f);
	}

	GetCapsuleComponent()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
	StepDistance = 0.0f;
	LastStepLocation = GetActorLocation();
}

// ---------------------------------------------------------------- Input

void AHuman::SetupPlayerInputComponent(UInputComponent* InputComponent)
{
	Super::SetupPlayerInputComponent(InputComponent);

	InputComponent->BindAxis("InputTurnX", this, &AHuman::InputTurnX);
	InputComponent->BindAxis("InputTurnY", this, &AHuman::InputTurnY);
	InputComponent->BindAxis("InputMoveFront", this, &AHuman::InputMoveFront);
	InputComponent->BindAxis("InputMoveBack", this, &AHuman::InputMoveFront);
	InputComponent->BindAxis("InputMoveRight", this, &AHuman::InputMoveRight);
	InputComponent->BindAxis("InputMoveLeft", this, &AHuman::InputMoveRight);
	InputComponent->BindAction("InputAction", IE_Pressed, this, &AHuman::InputAction);
	InputComponent->BindAction("InputTake", IE_Pressed, this, &AHuman::InputTake);
	InputComponent->BindAction("InputDrop", IE_Pressed, this, &AHuman::InputDropPressed);
	InputComponent->BindAction("InputDrop", IE_Released, this, &AHuman::InputDropReleased);
	InputComponent->BindAction("InputApply", IE_Pressed, this, &AHuman::InputApply);
	InputComponent->BindAction("InputJump", IE_Pressed, this, &AHuman::InputJump);
	InputComponent->BindAction("InputSlot1", IE_Pressed, this, &AHuman::InputSlot1);
	InputComponent->BindAction("InputSlot2", IE_Pressed, this, &AHuman::InputSlot2);
	InputComponent->BindAction("InputSlot3", IE_Pressed, this, &AHuman::InputSlot3);
	InputComponent->BindAction("InputSlot4", IE_Pressed, this, &AHuman::InputSlot4);
	InputComponent->BindAction("InputRun", IE_Pressed, this, &AHuman::InputRunPressed);
	InputComponent->BindAction("InputRun", IE_Released, this, &AHuman::InputRunReleased);
	InputComponent->BindAction("InputCrouch", IE_Pressed, this, &AHuman::InputCrouch);
}

void AHuman::TurnFlashlight()
{
	FVector EyeLocation;
	FRotator EyeRotation;
	GetController()->GetActorEyesViewPoint(EyeLocation, EyeRotation);
	FlashlightComponent->SetWorldRotation(EyeRotation);
}

void AHuman::InputTurnX(float Value)
{
	if (Mode <= HM_Bed)
	{
		CastChecked<APlayerController>(GetController())->AddYawInput(Value);
		TurnFlashlight();
	}
}

void AHuman::InputTurnY(float Value)
{
	if (Mode <= HM_Bed)
	{
		CastChecked<APlayerController>(GetController())->AddPitchInput(Value);
		TurnFlashlight();
	}
}

void AHuman::AddWalkInput(float YawOffset, float Value)
{
	FRotator Rotation = GetControlRotation();
	Rotation.Yaw += YawOffset;

	if (Mode == HM_Walk)
	{
		AddMovementInput(Rotation.Vector(), Value, true);
	}
	else if (Mode == HM_Cupboard && CupboardState == 1)
	{
		CupboardInput += Rotation.Vector() * Value;
	}
}

void AHuman::InputMoveFront(float Value)
{
	AddWalkInput(0.0f, Value);
}

void AHuman::InputMoveRight(float Value)
{
	AddWalkInput(90.0f, Value);

	if (Mode == HM_Banana && FMath::Abs(Value) > 0.0f)
	{
		// Steering to the side ends the slide
		BananaSlip->Banana->Destroy();
		delete BananaSlip;
		BananaSlip = nullptr;
		Mode = HM_Walk;
		EventSlippingOnBanana();
	}
}

void AHuman::InputJump()
{
	if (Mode != HM_Mantrap)
	{
		Jump();
		return;
	}

	JumpTimes.Add(GetWorld()->RealTimeSeconds);
	if (JumpTimes.Num() > 15)
	{
		JumpTimes.RemoveAt(0);
	}

	// Free once four jumps were made within four seconds, but not before the fifth jump
	for (int32 Index = 0; Index < JumpTimes.Num() - 4; ++Index)
	{
		if (JumpTimes[Index + 3] - JumpTimes[Index] <= 4.0f)
		{
			JumpTimes.Empty();
			Mantrap->bSprung = 1;
			Mantrap->StaticMeshComponent->SetStaticMesh(Mantrap->DefuseStaticMesh);
			Mantrap->FlatComponent->SetMode(EFlatMode::FM_Free);
			Mantrap = nullptr;
			Mode = HM_Walk;
			break;
		}
	}
}

void AHuman::InputRunPressed()
{
	if (bCrouched)
	{
		StandUp();
	}
	bWantRun = true;
}

void AHuman::InputRunReleased()
{
	bWantRun = false;
}

void AHuman::InputCrouch()
{
	if (Mode == HM_Walk)
	{
		if (bCrouched)
		{
			StandUp();
		}
		else
		{
			CrouchDown();
		}
	}
}

void AHuman::InputAction()
{
	if (Mode == HM_Bed)
	{
		if (BedState == BS_Lying)
		{
			BedState = BS_MoveOut;
			BedBlend = 0.0f;
		}
		return;
	}

	FHitResult Hit;
	if (TraceView(Hit, false))
	{
		AFlatActor* Item = CastChecked<AFlatActor>(Hit.GetActor());

		// The player's own bed starts the next round
		ABed* HitBed = Cast<ABed>(Item);
		if (HitBed && HitBed->bPlayerBed)
		{
			AHelloNeighborRebornGameMode* GameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
			if (GameMode)
			{
				GameMode->NextRound();
			}
			return;
		}

		UActionComponent* ActionComponent = Item->FindComponentByClass<UActionComponent>();
		if (ActionComponent)
		{
			ActionComponent->Execute(this, Hit.GetComponent());
			Item->OnActionComponent();
		}
	}
}

void AHuman::InputTake()
{
	FHitResult Hit;
	if (!TraceView(Hit, false))
	{
		return;
	}

	AFlatActor* Item = CastChecked<AFlatActor>(Hit.GetActor());
	AMantrap* HitMantrap = Cast<AMantrap>(Item);
	if (HitMantrap && (!HitMantrap->bSprung || Mantrap == HitMantrap))
	{
		if (Mantrap != HitMantrap)
		{
			Trap(HitMantrap);
		}
		return;
	}

	if (Item->FlatComponent->Type != EFlatType::FT_Physic || !Item->CanTake())
	{
		return;
	}

	// Without an inventory widget (not part of the original) there is only the hand
	UInventory* Inventory = UInventory::Instance;
	if (Inventory && Inventory->FindFreeSlot() == INDEX_NONE)
	{
		return;
	}

	if (LeftHandleComponent->Item && Inventory)
	{
		AFlatActor* OldItem = LeftHandleComponent->Item;
		LeftHandleComponent->Release();
		OldItem->FlatComponent->SetMode(EFlatMode::FM_Inventory);
	}

	if (Inventory)
	{
		Inventory->AddItem(Item);
	}
	LeftHandleComponent->Take(Item, false);
}

void AHuman::InputDropPressed()
{
	bDropPressed = true;
	DropTime = 0.0f;
}

void AHuman::InputDropReleased()
{
	if (!bDropPressed)
	{
		return;
	}
	bDropPressed = false;

	AFlatActor* Item = LeftHandleComponent->Item;
	if (!Item)
	{
		return;
	}

	LeftHandleComponent->Release();
	int32 NextSlot = INDEX_NONE;
	if (UInventory::Instance)
	{
		UInventory::Instance->RemoveSelected(NextSlot);
	}
	if (NextSlot != INDEX_NONE)
	{
		SelectSlot(NextSlot);
	}

	if (DropTime >= 0.2f)
	{
		FVector EyeLocation;
		FRotator EyeRotation;
		GetController()->GetActorEyesViewPoint(EyeLocation, EyeRotation);
		const FVector Look = EyeRotation.Vector();

		Item->GetRootPrimitive()->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Item->SetActorLocation(EyeLocation + Look * GetCapsuleComponent()->GetScaledCapsuleRadius());
		Item->FlatComponent->ThrowVelocity = Look * 800.0f + GetVelocity() * 0.5f;
		Item->FlatComponent->ThrowDelay = 0.05f;
	}
}

void AHuman::InputApply()
{
	AFlatActor* Item = LeftHandleComponent->Item;
	if (!Item)
	{
		return;
	}

	FHitResult Hit;
	if (Item->GetApplyComponent() && TraceView(Hit, true))
	{
		LeftHandleComponent->Release();
		const bool bUsed = Item->GetApplyComponent()->Execute(this, Cast<AFlatActor>(Hit.GetActor()), Hit.GetComponent());
		if (bUsed)
		{
			int32 NextSlot = INDEX_NONE;
			if (UInventory::Instance)
			{
				UInventory::Instance->RemoveSelected(NextSlot);
			}
			if (NextSlot != INDEX_NONE)
			{
				SelectSlot(NextSlot);
			}
		}
		else
		{
			LeftHandleComponent->Take(Item, true);
		}

		Item->OnActionApply(Hit.GetActor());
		if (bUsed)
		{
			return;
		}
	}

	UInteractiveComponent* InteractiveComponent = Item->GetInteractiveComponent();
	if (InteractiveComponent)
	{
		InteractiveComponent->SetInteract(this, !InteractiveComponent->bInteract);
	}
}

void AHuman::InputSlot1() { SelectSlot(0); }
void AHuman::InputSlot2() { SelectSlot(1); }
void AHuman::InputSlot3() { SelectSlot(2); }
void AHuman::InputSlot4() { SelectSlot(3); }

void AHuman::SelectSlot(int32 Slot)
{
	UInventory* Inventory = UInventory::Instance;
	if (!Inventory)
	{
		return;
	}

	if (Slot == Inventory->Selected)
	{
		Inventory->ShowInventory(Slot);
		return;
	}

	AFlatActor* OldItem = LeftHandleComponent->Item;
	if (OldItem)
	{
		LeftHandleComponent->Release();
		OldItem->FlatComponent->SetMode(EFlatMode::FM_Inventory);
	}

	Inventory->Selected = Slot;
	Inventory->ShowInventory(Slot);

	AFlatActor* NewItem = Inventory->Items.IsValidIndex(Slot) ? Inventory->Items[Slot] : nullptr;
	if (NewItem)
	{
		NewItem->SetActorLocation(GetActorLocation());
		LeftHandleComponent->Take(NewItem, false);
	}
}

bool AHuman::TraceView(FHitResult& OutHit, bool bIncludeHold) const
{
	const APlayerController* PlayerController = CastChecked<APlayerController>(GetController());
	const FVector Start = PlayerController->PlayerCameraManager->GetCameraLocation();
	const FVector Look = PlayerController->PlayerCameraManager->GetCameraRotation().Vector();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (LeftHandleComponent->Item)
	{
		Params.AddIgnoredActor(LeftHandleComponent->Item);
	}

	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByChannel(Hits, Start, Start + Look * ActiveDistance, ECC_PhysicsBody, Params);
	for (const FHitResult& Hit : Hits)
	{
		AActor* Actor = Hit.GetActor();
		if (Actor)
		{
			// Things you look through
			const AWater* Water = Cast<AWater>(Actor);
			if (Actor->IsA(AForkSegment::StaticClass()) || Actor->IsA(APhysicsVolume::StaticClass()) || (Water && Water->Mode != EWaterMode::WM_Ice))
			{
				continue;
			}
		}

		const AFlatActor* Item = Cast<AFlatActor>(Actor);
		if (!Item || (!bIncludeHold && Item->FlatComponent->Mode == EFlatMode::FM_Hold))
		{
			return false;
		}
		OutHit = Hit;
		return true;
	}
	return false;
}

// ---------------------------------------------------------------- Special modes

void AHuman::LeaveMode()
{
	BaseEyeHeight = DefaultEyeHeight;
	Mode = HM_Walk;
	bRunning = false;
	GetCharacterMovement()->Activate();
	StandUp();
}

void AHuman::StandUp()
{
	if (bCrouched)
	{
		bCrouched = 0;
		GetCapsuleComponent()->SetCapsuleHalfHeight(StandHalfHeight);
		GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	}
}

void AHuman::CrouchDown()
{
	if (!bCrouched)
	{
		bCrouched = 1;
		GetCapsuleComponent()->SetCapsuleHalfHeight(GetCharacterMovement()->CrouchedHalfHeight);
		GetCharacterMovement()->MaxWalkSpeed = 300.0f;
	}
}

void AHuman::Trap(AMantrap* NewMantrap)
{
	Mode = HM_Mantrap;
	Mantrap = NewMantrap;
	Mantrap->StaticMeshComponent->SetStaticMesh(Mantrap->DefuseStaticMesh);
	Mantrap->bSprung = 1;
	AFlatActor::PlayItemSound(Mantrap, Mantrap->Sound, true, Mantrap->Host == EMantrapHost::MH_Sosed);

	bShake = 1;
	ShakePhase = 0.0f;
	ShakeAmplitude = 8.0f;
	ShakeRotation = GetController()->GetControlRotation();
}

void AHuman::HideInCupboard(AActor* NewCupboard)
{
	Mode = HM_Cupboard;
	Cupboard = NewCupboard;
	CupboardFrom = GetActorLocation();

	FRotator Rotation = Cupboard->GetActorRotation();
	Rotation.Yaw += 90.0f;
	const FVector Offset = Rotation.Vector() * 12.0f;
	const FVector Location = Cupboard->GetActorLocation();
	CupboardTo = FVector(Location.X + Offset.X, Location.Y + Offset.Y, CupboardFrom.Z);

	CupboardState = 0;
	CupboardBlend = 0.0f;
	CupboardTime = 0.0f;
	GetCharacterMovement()->Deactivate();
}

void AHuman::LieInBed(AActor* NewBed)
{
	Mode = HM_Bed;
	BedState = BS_LowerEyes;
	Bed = NewBed;
	BedFrom = GetActorLocation();
	BedOldEyeHeight = BaseEyeHeight;
	BedBlend = 0.0f;
	BedTo = Bed->GetActorLocation();
	BedTo.Z = BedFrom.Z;
	BedTime = 0.0f;
	BedEyeHeight = 11.0f - (GetActorLocation().Z - Bed->GetActorLocation().Z);
	GetCharacterMovement()->Deactivate();
}

void AHuman::Caught(const FVector& LookAt)
{
	if (Mode <= HM_Bed)
	{
		Mode = HM_Caught;
		CaughtLookAt = LookAt;
		CaughtState = 0;
		CaughtRotation = GetController()->GetControlRotation();
		CaughtBlend = 0.0f;
		UGameplayStatics::PlaySound2D(this, DieSound);
	}
}

void AHuman::SlipOnBanana(float Duration, AActor* Banana)
{
	if (BananaSlip)
	{
		BananaSlip->Duration += Duration;
	}
	else
	{
		BananaSlip = new FBananaSlip();
		BananaSlip->Duration = Duration;
		BananaSlip->Time = 0.0f;
		BananaSlip->Direction = GetControlRotation().Vector();
		BananaSlip->Banana = Banana;
	}
	Mode = HM_Banana;
}

// ---------------------------------------------------------------- Tick

void AHuman::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bDropPressed)
	{
		DropTime += DeltaSeconds;
	}

	// Everything below needs a controller (the original does not check)
	if (!GetController())
	{
		return;
	}

	TickShake(DeltaSeconds);

	switch (Mode)
	{
	case HM_Walk:
		TickRun(DeltaSeconds);
		break;
	case HM_Mantrap:
		// Meant to forget jumps after four seconds. The original subtracts the wrong way round, so it never does.
		if (JumpTimes.Num() && JumpTimes[0] - GetWorld()->RealTimeSeconds >= 4.0f)
		{
			JumpTimes.RemoveAt(0);
		}
		break;
	case HM_Cupboard:
		TickCupboard(DeltaSeconds);
		break;
	case HM_Bed:
		TickBed(DeltaSeconds);
		break;
	case HM_Caught:
		TickCaught(DeltaSeconds);
		break;
	case HM_Banana:
		TickBanana(DeltaSeconds);
		break;
	}

	TickEyeEffect(DeltaSeconds);
	TickSteps();

	TickSaveKeys();
}

/** 7 saves and 8 loads, when the key is let go. Left over from the development of the original. */
void AHuman::TickSaveKeys()
{
	static bool bSavePressed = false;
	static bool bLoadPressed = false;

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController)
	{
		return;
	}

	if (PlayerController->IsInputKeyDown(EKeys::Seven))
	{
		bSavePressed = true;
	}
	else if (bSavePressed)
	{
		bSavePressed = false;
		const FString Filename = AHelloNeighborRebornGameMode::GetSaveFilename();
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("SavedTo: ") + Filename);
		if (AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
		{
			GameMode->SaveGame(Filename);
		}
	}

	if (PlayerController->IsInputKeyDown(EKeys::Eight))
	{
		bLoadPressed = true;
	}
	else if (bLoadPressed)
	{
		bLoadPressed = false;
		const FString Filename = AHelloNeighborRebornGameMode::GetSaveFilename();
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("LoadTo: ") + Filename);
		AHelloNeighborRebornGameMode::PendingLoad = Filename;
		PlayerController->RestartLevel();
	}
}

void AHuman::SetViewRoll(float Roll)
{
	FRotator Rotation = GetController()->GetControlRotation();
	Rotation.Roll = Roll;
	GetController()->SetControlRotation(Rotation);
}

void AHuman::TickShake(float DeltaSeconds)
{
	if (bShake)
	{
		ShakePhase += DeltaSeconds * PI * 32.0f;
		ShakeAmplitude -= DeltaSeconds * 30.0f;
		if (ShakeAmplitude < 0.0f)
		{
			ShakeAmplitude = 0.0f;
			bShake = 0;
		}

		FRotator Rotation = ShakeRotation;
		Rotation.Roll += FMath::Sin(ShakePhase) * ShakeAmplitude;
		GetController()->SetControlRotation(Rotation);
	}
}

bool AHuman::IsRunningForward() const
{
	return bWantRun && !bCrouched && GetVelocity().Size() > 0.0f
		&& FVector::DotProduct(GetVelocity().GetSafeNormal(), GetController()->GetControlRotation().Vector()) > 0.75f;
}

void AHuman::TickRun(float DeltaSeconds)
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController && PlayerController->PlayerCameraManager->bEnableFading)
	{
		PlayerController->PlayerCameraManager->StopCameraFade();
	}

	if (IsRunningForward())
	{
		if (!bRunning)
		{
			RunEyeHeight = BaseEyeHeight;
			bRunning = true;
			RunPhase = 0.0f;
			GetCharacterMovement()->MaxWalkSpeed = 1200.0f;
		}
	}
	else if (bRunning)
	{
		// The run key has to be pressed again after this
		bRunning = false;
		bWantRun = false;
		if (!bCrouched)
		{
			GetCharacterMovement()->MaxWalkSpeed = 600.0f;
		}
		BaseEyeHeight = RunEyeHeight;
		SetViewRoll(0.0f);
	}

	if (bRunning)
	{
		RunPhase += FMath::DegreesToRadians(GetVelocity().Size() * DeltaSeconds);
		BaseEyeHeight = RunEyeHeight + FMath::Sin(RunPhase) * 10.0f;
		SetViewRoll(FMath::Sin(RunPhase * 0.5f));
	}
}

void AHuman::TickCupboard(float DeltaSeconds)
{
	CupboardTime += DeltaSeconds;

	if (CupboardState == 0)
	{
		CupboardBlend += DeltaSeconds * 4.0f;
		if (CupboardBlend >= 1.0f)
		{
			CupboardState = 1;
			CupboardInput = FVector::ZeroVector;
			SetActorLocation(CupboardTo);
		}
		else
		{
			SetActorLocation(FMath::Lerp(CupboardFrom, CupboardTo, CupboardBlend));
		}
	}
	else if (CupboardState == 1 && CupboardInput != FVector::ZeroVector)
	{
		// Lean a little to the side, 5 units at most
		const FVector Side = Cupboard->GetActorRotation().Vector();
		const FVector OldLocation = GetActorLocation();
		SetActorLocation(OldLocation + Side * FVector::DotProduct(Side, CupboardInput.GetSafeNormal()) * 5.0f * DeltaSeconds);
		if (FVector::Dist(GetActorLocation(), CupboardTo) >= 5.0f)
		{
			SetActorLocation(OldLocation);
		}
		CupboardInput = FVector::ZeroVector;
	}
}

void AHuman::TickBed(float DeltaSeconds)
{
	BedTime += DeltaSeconds;
	if (BedState == BS_Lying)
	{
		return;
	}

	BedBlend += DeltaSeconds * 2.0f;
	const bool bDone = BedBlend >= 1.0f;

	switch (BedState)
	{
	case BS_LowerEyes:
		BaseEyeHeight = bDone ? BedEyeHeight : FMath::Lerp(BedOldEyeHeight, BedEyeHeight, BedBlend);
		if (bDone)
		{
			BedState = BS_MoveIn;
			BedBlend = 0.0f;
		}
		break;

	case BS_MoveIn:
		SetActorLocation(bDone ? BedTo : FMath::Lerp(BedFrom, BedTo, BedBlend));
		if (bDone)
		{
			BedState = BS_Lying;
		}
		break;

	case BS_MoveOut:
		SetActorLocation(bDone ? BedFrom : FMath::Lerp(BedTo, BedFrom, BedBlend));
		if (bDone)
		{
			BedState = BS_RaiseEyes;
			BedBlend = 0.0f;
		}
		break;

	case BS_RaiseEyes:
		if (bDone)
		{
			LeaveMode();
			BaseEyeHeight = BedOldEyeHeight;
		}
		else
		{
			BaseEyeHeight = FMath::Lerp(BedEyeHeight, BedOldEyeHeight, BedBlend);
		}
		break;
	}
}

void AHuman::TickCaught(float DeltaSeconds)
{
	if (CaughtState == 0)
	{
		// Turn towards him
		const FRotator Target = (CaughtLookAt - GetActorLocation()).GetSafeNormal().Rotation();
		CaughtBlend += DeltaSeconds * 4.0f;
		if (CaughtBlend >= 1.0f)
		{
			CaughtBlend = 1.0f;
			CaughtState = 1;
			CastChecked<APlayerController>(GetController())->PlayerCameraManager->StartCameraFade(0.0f, 1.0f, 0.5f, FLinearColor(FColor::Black), false, true);
		}
		GetController()->SetControlRotation(CaughtRotation + (Target - CaughtRotation).GetNormalized() * CaughtBlend);
	}
	else if (CaughtState == 1)
	{
		float Light = 0.0f;
		if (PostProcessMaterialDynamic)
		{
			PostProcessMaterialDynamic->GetScalarParameterValue(TEXT("Light"), Light);
			Light = FMath::Max(Light - DeltaSeconds, 0.0f);
			PostProcessMaterialDynamic->SetScalarParameterValue(TEXT("Light"), Light);
		}
		if (Light <= 0.0f)
		{
			CaughtState = 2;
		}
	}
}

void AHuman::TickBanana(float DeltaSeconds)
{
	BananaSlip->Time += DeltaSeconds;
	if (BananaSlip->Time >= BananaSlip->Duration)
	{
		delete BananaSlip;
		BananaSlip = nullptr;
		Mode = HM_Walk;
	}
	else
	{
		AddMovementInput(BananaSlip->Direction, 1.0f);
	}
}

/** Moves Value towards Target and returns true once it is there. */
static bool MoveTowards(float& Value, float Target, float Step)
{
	if (Value == Target)
	{
		return true;
	}
	if (FMath::Abs(Value - Target) > Step)
	{
		Value += FMath::Sign(Target - Value) * Step;
	}
	else
	{
		Value = Target;
	}
	return false;
}

void AHuman::TickEyeEffect(float DeltaSeconds)
{
	if (!EyePostProcessVolume)
	{
		return;
	}
	FPostProcessSettings& Settings = EyePostProcessVolume->Settings;

	if (!bEyeEffectReached)
	{
		bEyeEffectReached = MoveTowards(Settings.DepthOfFieldScale, EyeDepthOfFieldScale, DeltaSeconds);
		for (int32 Axis = 0; Axis < 3; ++Axis)
		{
			if (!MoveTowards(Settings.ColorGamma[Axis], EyeColorGamma[Axis], DeltaSeconds * 0.5f))
			{
				bEyeEffectReached = false;
			}
		}
	}
	else if (bEyeEffect)
	{
		EyeEffectTime -= DeltaSeconds;
		if (EyeEffectTime <= 0.0f)
		{
			bEyeEffect = 0;
			Settings.DepthOfFieldFocalDistance = 0.0f;
			Settings.DepthOfFieldScale = 0.0f;
			Settings.ColorGamma = FVector(1.0f, 1.0f, 1.0f);
		}
	}
}

void AHuman::TickSteps()
{
	if (GetVelocity().Size() <= 0.0f)
	{
		return;
	}

	const FVector Location = GetActorLocation();
	StepDistance += (Location - LastStepLocation).Size2D();
	LastStepLocation = Location;
	if (StepDistance <= 200.0f)
	{
		return;
	}
	StepDistance = 0.0f;

	const FSound& StepSound = bRunning ? RunStepSound : bCrouched ? CrouchStepSound : WalkStepSound;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	const FVector End = Location - FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.1f);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Location, End, ECC_WorldStatic, Params)
		&& Hit.GetActor() && !Hit.GetActor()->IsA(ALandscape::StaticClass()))
	{
		UGameplayStatics::PlaySound2D(this, StepSound.Sound);

		ASosed* Sosed = ASosed::Get();
		if (Sosed && !ALogicVolume::IsInside(EVolumeType::VT_NoVisible, Location))
		{
			Sosed->HearSound(StepSound, Location, nullptr);
		}
	}
}

// ---------------------------------------------------------------- Being seen

float AHuman::IsVisibleFrom(const FVector& Start, const FVector& Direction, float Distance, float AngleWidth, float AngleHeight, AActor* IgnoredActor) const
{
	if (Mode > HM_Mantrap)
	{
		return 0.0f;
	}

	const FVector Location = GetActorLocation();
	const FVector Side = FVector::CrossProduct((Start - Location).GetSafeNormal(), FVector::UpVector) * GetCapsuleComponent()->GetScaledCapsuleRadius();
	const FVector Up(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	const FVector Points[6] = { Location - Side + Up, Location + Up, Location + Side + Up, Location - Side, Location, Location + Side };

	float Visible = 0.0f;
	for (const FVector& Point : Points)
	{
		if (IsPointVisibleFrom(Point, Start, Direction, Distance, AngleWidth, AngleHeight, IgnoredActor))
		{
			Visible += 0.16f;
		}
	}
	return Visible;
}

bool AHuman::IsPointVisibleFrom(const FVector& Point, const FVector& Start, const FVector& Direction, float Distance, float AngleWidth, float AngleHeight, AActor* IgnoredActor) const
{
	if (FVector::Dist(Start, Point) >= Distance || ALogicVolume::IsInside(EVolumeType::VT_NoVisible, GetActorLocation()))
	{
		return false;
	}

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (IgnoredActor)
	{
		Params.AddIgnoredActor(IgnoredActor);
	}
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Point, ECC_PhysicsBody, Params))
	{
		return false;
	}

	// The exe takes the part to the side out for the second angle but does not normalize it again, so both angles are the same
	const FVector ToPoint = (Point - Start).GetSafeNormal();
	const FVector Right = FVector::CrossProduct(Direction, FVector::UpVector).GetSafeNormal();
	const float CosWidth = FVector::DotProduct(Direction, ToPoint);
	const float CosHeight = FVector::DotProduct(Direction, ToPoint - Right * FVector::DotProduct(Right, ToPoint));
	if ((CosHeight < 0.0f && CosWidth <= 0.0f) || FMath::Acos(CosWidth) > AngleWidth * 0.5f)
	{
		return false;
	}
	if ((AngleHeight < PI && CosHeight <= 0.0f) || FMath::Acos(CosHeight) > AngleHeight * 0.5f)
	{
		return false;
	}
	return true;
}
