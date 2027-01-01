// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ASwitcher::ASwitcher()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	PartComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PartComponent"));
	PartComponent->SetCanEverAffectNavigation(false);
	PartComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	PartComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	PartComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	PartComponent->AttachTo(StaticMeshComponent);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Static;
	Time = 0.5f;

	ActionComponent->OnAction.BindUObject(this, &ASwitcher::OnAction);
	FlatComponent->OnCollide.AddUObject(this, &ASwitcher::OnCollide);
	HelperComponent->OnSaveState.AddUObject(this, &ASwitcher::SaveSwitcherState);
	HelperComponent->OnLoadState.AddUObject(this, &ASwitcher::LoadSwitcherState);
	HelperComponent->OnCompareState.AddUObject(this, &ASwitcher::CompareSwitcherState);
	HelperComponent->OnSaveGame.AddUObject(this, &ASwitcher::SerializeSwitcher);
	HelperComponent->OnLoadGame.AddUObject(this, &ASwitcher::SerializeSwitcher);
}

void ASwitcher::BeginPlay()
{
	Super::BeginPlay();

	const FTransform Relative = PartComponent->GetRelativeTransform();
	StartLocation = Relative.GetLocation();
	StartRotation = Relative.Rotator();
	if (ElectricComponent->bLocalElectricity)
	{
		SetOn();
	}
	else
	{
		SetOff();
	}
	SaveSwitcherState(0);
}

void ASwitcher::SetOn()
{
	State = SS_On;
	Blend = 1.0f;
	PartComponent->SetRelativeLocationAndRotation(StartLocation + Delta.Location, StartRotation + Delta.Rotation);
	ElectricComponent->bLocalElectricity = true;
	ElectricComponent->Restore();
}

void ASwitcher::SetOff()
{
	State = SS_Off;
	Blend = 0.0f;
	PartComponent->SetRelativeLocationAndRotation(StartLocation, StartRotation);
	ElectricComponent->bLocalElectricity = false;
	ElectricComponent->Restore();
}

void ASwitcher::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	const bool bNotifySosed = !(User && User->IsA(ASosed::StaticClass()));
	if (State == SS_On || State == SS_TurningOn)
	{
		PlayItemSound(this, OffSound, true, bNotifySosed);
		State = SS_TurningOff;
	}
	else
	{
		PlayItemSound(this, OnSound, true, bNotifySosed);
		State = SS_TurningOn;
	}
}

void ASwitcher::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	// A bullet of the toy gun flips the power, but the original does not move the handle
	if (OtherActor && OtherActor->IsA(ABullet::StaticClass()))
	{
		ElectricComponent->bLocalElectricity = !ElectricComponent->bLocalElectricity;
		ElectricComponent->Update();
	}
}

void ASwitcher::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == SS_TurningOn)
	{
		Blend += DeltaSeconds / Time;
		if (Blend >= 1.0f)
		{
			State = SS_On;
			Blend = 1.0f;
			PartComponent->SetRelativeLocationAndRotation(StartLocation + Delta.Location, StartRotation + Delta.Rotation);
			ElectricComponent->bLocalElectricity = true;
			ElectricComponent->Update();
			return;
		}
	}
	else if (State == SS_TurningOff)
	{
		Blend -= DeltaSeconds / Time;
		if (Blend <= 0.0f)
		{
			State = SS_Off;
			Blend = 0.0f;
			PartComponent->SetRelativeLocationAndRotation(StartLocation, StartRotation);
			ElectricComponent->bLocalElectricity = false;
			ElectricComponent->Update();
			return;
		}
	}
	else
	{
		return;
	}
	PartComponent->SetRelativeLocationAndRotation(StartLocation + Delta.Location * Blend, StartRotation + Delta.Rotation.GetNormalized() * Blend);
}

void ASwitcher::SaveSwitcherState(int32 Slot)
{
	bSavedOff[Slot] = !ElectricComponent->bLocalElectricity;
}

void ASwitcher::LoadSwitcherState(int32 Slot, bool bReset)
{
	if (bReset)
	{
		if (bSavedOff[Slot])
		{
			SetOff();
		}
		else
		{
			SetOn();
		}
	}
	else if (bSavedOff[Slot])
	{
		if (State == SS_On || State == SS_TurningOn)
		{
			State = SS_TurningOff;
		}
	}
	else if (State == SS_Off || State == SS_TurningOff)
	{
		State = SS_TurningOn;
	}
}

void ASwitcher::CompareSwitcherState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = bSavedOff[Slot] == !ElectricComponent->bLocalElectricity;
	}
}

void ASwitcher::SerializeSwitcher(FArchive& Ar)
{
	Ar << bSavedOff[0];
	Ar << bSavedOff[1];
}
