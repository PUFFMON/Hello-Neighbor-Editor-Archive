// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Traps.h"
#include "Gameplay/World/LogicVolume.h"

AFlatActor::AFlatActor()
{
	PrimaryActorTick.bCanEverTick = true;

	FlatComponent = CreateDefaultSubobject<UFlatComponent>(TEXT("FlatComponent"));

	WaterComponent = CreateDefaultSubobject<UWaterComponent>(TEXT("WaterComponent"));

	HelperComponent = CreateDefaultSubobject<UHelperComponent>(TEXT("HelperComponent"));

	OnActorHit.AddDynamic(this, &AFlatActor::OnHit);


	HelperComponent->OnSaveState.AddUObject(this, &AFlatActor::SaveFlatState);
	HelperComponent->OnLoadState.AddUObject(this, &AFlatActor::LoadFlatState);
	HelperComponent->OnCompareState.AddUObject(this, &AFlatActor::CompareFlatState);
	HelperComponent->OnSaveGame.AddUObject(this, &AFlatActor::SaveFlatGame);
	HelperComponent->OnLoadGame.AddUObject(this, &AFlatActor::LoadFlatGame);
}

void AFlatActor::BeginPlay()
{
	Super::BeginPlay();

	TArray<UPrimitiveComponent*> Primitives;
	GetComponents(Primitives);
	for (UPrimitiveComponent* Primitive : Primitives)
	{
		Primitive->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
		Primitive->bGenerateOverlapEvents = true;

		// A skeletal mesh component without a model has none
		if (FBodyInstance* Body = Primitive->GetBodyInstance())
		{
			Body->SetInstanceNotifyRBCollision(true);
			Body->SetMassScale(10.0f);
		}
	}

	SaveFlatState(0);

	Sosed = nullptr;
	bSeenBySosed = false;
	CollideSoundTime = 10.0f;
	SosedCheckTime = FMath::FRand() * 0.3f;

	AHelloNeighborRebornGameMode* GameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode)
	{
		GameMode->OnResetRound.AddUObject(this, &AFlatActor::ResetRound);
	}
}

void AFlatActor::BeginDestroy()
{
	Super::BeginDestroy();

	if (ATraps* Traps = ATraps::Get())
	{
		Traps->OnActorDestroyed(this);
	}
}

void AFlatActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!Sosed)
	{
		Sosed = ASosed::Get();
	}

	if (Sosed)
	{
		SosedCheckTime -= DeltaSeconds;
		if (SosedCheckTime <= 0.0f)
		{
			SosedCheckTime = FMath::Fmod(SosedCheckTime, 0.33f);
			if (!Sosed->CanSee(this))
			{
				bSeenBySosed = false;
			}
			else if (!bSeenBySosed)
			{
				bSeenBySosed = true;
				Sosed->SeeItem(this);
			}
		}
	}

	CollideSoundTime += DeltaSeconds;
}

void AFlatActor::Remove()
{
	FlatComponent->WakeNeighbours();
	Destroy();
}

bool AFlatActor::CanTake() const
{
	return true;
}

UPrimitiveComponent* AFlatActor::GetRootPrimitive() const
{
	return Cast<UPrimitiveComponent>(RootComponent);
}

UApplyComponent* AFlatActor::GetApplyComponent() const
{
	return FindComponentByClass<UApplyComponent>();
}

UInteractiveComponent* AFlatActor::GetInteractiveComponent() const
{
	return FindComponentByClass<UInteractiveComponent>();
}

void AFlatActor::PlayItemSound(AActor* Source, const FSound& Sound, bool bPlay, bool bNotifySosed)
{
	const FVector Location = CastChecked<UPrimitiveComponent>(Source->GetRootComponent())->Bounds.Origin;

	if (bPlay)
	{
		UGameplayStatics::PlaySoundAtLocation(Source, Sound.Sound, Location);
	}

	if (bNotifySosed)
	{
		ASosed* Neighbour = ASosed::Get();
		if (Neighbour)
		{
			float Radius = 999999.0f;
			switch (Sound.Category)
			{
			case ESoundCategory::FSC_Silent: Radius = 250.0f; break;
			case ESoundCategory::FSC_Medium: Radius = 500.0f; break;
			case ESoundCategory::FSC_Loud: Radius = 1000.0f; break;
			}

			if (FVector::Dist(Neighbour->GetActorLocation(), Location) <= Radius && !ALogicVolume::IsInside(EVolumeType::VT_NoVisible, Location))
			{
				Neighbour->HearSound(Sound, Location, Source);
			}
		}
	}
}

void AFlatActor::OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit)
{
	if (GetVelocity().Size() > 100.0f && normalImpulse.Size() > 4000.0f && CollideSoundTime > 0.1f)
	{
		CollideSoundTime = 0.0f;
		PlayItemSound(this, FlatComponent->CollideSound, true, false);
	}

	AWindow* Window = Cast<AWindow>(pOtherActor);
	if (Window)
	{
		Window->HitByItem(this, normalImpulse, hit.GetComponent());
	}


	FlatComponent->OnCollide.Broadcast(pOtherActor, normalImpulse, hit);
}

void AFlatActor::ResetRound()
{
	if (IsActorInitialized() && !IsPendingKill() && IsValidLowLevel()
		&& FlatComponent->Restore == EFlatRestore::FR_Default
		&& FlatComponent->Mode != EFlatMode::FM_HandleHuman
		&& FlatComponent->Mode != EFlatMode::FM_HandleSosed
		&& FlatComponent->Mode != EFlatMode::FM_Inventory)
	{
		if (FlatComponent->bRemoveOnReset)
		{
			Destroy();
		}
		else if (!IsA(AWindow::StaticClass())
			&& (IsA(AHandset::StaticClass()) || !ALogicVolume::IsInside(EVolumeType::VT_NoVisible, GetActorLocation())))
		{
			HelperComponent->OnLoadState.Broadcast(0, true);
		}
	}

	EventRefreshGameData();
}

void AFlatActor::SaveFlatState(int32 Slot)
{
	SavedLocation[Slot] = GetActorLocation();
	SavedRotation[Slot] = GetActorRotation();
	SavedMode[Slot] = FlatComponent->Mode;
	SavedAttachParent[Slot] = RootComponent->AttachParent;

	const FTransform Relative = RootComponent->GetRelativeTransform();
	SavedRelativeLocation[Slot] = Relative.GetLocation();
	SavedRelativeRotation[Slot] = Relative.GetRotation().Rotator();
}

void AFlatActor::LoadFlatState(int32 Slot, bool bReset)
{
	if (FlatComponent->Type == EFlatType::FT_Static)
	{
		return;
	}

	FlatComponent->SetMode(SavedMode[Slot]);
	SetActorLocation(SavedLocation[Slot]);
	SetActorRotation(SavedRotation[Slot]);

	if (FlatComponent->Mode == EFlatMode::FM_Attached)
	{
		RootComponent->DetachFromParent();
		RootComponent->SetRelativeLocation(SavedRelativeLocation[Slot]);
		RootComponent->SetRelativeRotation(SavedRelativeRotation[Slot]);
		RootComponent->AttachTo(SavedAttachParent[Slot]);
	}
}

void AFlatActor::CompareFlatState(int32 Slot, bool& bSame)
{
	if (bSame && FlatComponent->Type != EFlatType::FT_Static)
	{
		bSame = FVector::Dist(GetActorLocation(), SavedLocation[Slot]) < 100.0f && FlatComponent->Mode == SavedMode[Slot];
	}
}

static void SerializeRotator(FArchive& Ar, FRotator& Rotation)
{
	Ar << Rotation.Pitch << Rotation.Yaw << Rotation.Roll;
}

void AFlatActor::SaveFlatGame(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << SavedLocation[Slot];
		SerializeRotator(Ar, SavedRotation[Slot]);
		int32 ModeValue = (int32)SavedMode[Slot];
		Ar << ModeValue;
	}

	FVector Location = GetActorLocation();
	FRotator Rotation = GetActorRotation();
	FVector Scale = GetActorScale3D();
	Ar << Location;
	SerializeRotator(Ar, Rotation);
	Ar << Scale;
}

void AFlatActor::LoadFlatGame(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << SavedLocation[Slot];
		SerializeRotator(Ar, SavedRotation[Slot]);
		int32 ModeValue = 0;
		Ar << ModeValue;
		SavedMode[Slot] = (EFlatMode)ModeValue;
	}

	FVector Location;
	FRotator Rotation;
	FVector Scale;
	Ar << Location;
	SerializeRotator(Ar, Rotation);
	Ar << Scale;
	SetActorLocation(Location);
	SetActorRotation(Rotation);
	SetActorScale3D(Scale);
}

void AFlatActor::PlaceOn(const AActor* Base, const FVector& DeltaLocation, const FRotator& DeltaRotation, bool bTurnOffset)
{
	// The angles are added one by one, like in the exe
	const FRotator BaseRotation = Base->GetActorRotation();
	const FRotator Rotation(BaseRotation.Pitch + DeltaRotation.Pitch, BaseRotation.Yaw + DeltaRotation.Yaw, BaseRotation.Roll + DeltaRotation.Roll);
	SetActorLocation(Base->GetActorLocation() + (bTurnOffset ? Rotation : BaseRotation).RotateVector(DeltaLocation));
	SetActorRotation(Rotation);
}

void AFlatActor::SaveActorName(FArchive& Ar, const AActor* Actor)
{
	FString Name = Actor ? Actor->GetName() : FString();
	Ar << Name;
}

AFlatActor* AFlatActor::LoadActorByName(FArchive& Ar)
{
	FString Name;
	Ar << Name;
	for (TObjectIterator<AFlatActor> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetName() == Name)
		{
			return *It;
		}
	}
	return nullptr;
}
