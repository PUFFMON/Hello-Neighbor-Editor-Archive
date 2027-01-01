// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Cockshot.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"

ACockshot::ACockshot()
{
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	RootComponent = SkeletalMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;
	ElectricComponent->bLocalElectricity = false;
	PrimaryActorTick.bCanEverTick = true;
	MoveData.Speed = 100.0f;
	ShowTime = 1.0f;
	HideTime = 0.5f;
	DieTime = 0.1f;

	FlatComponent->OnCollide.AddUObject(this, &ACockshot::OnCollide);
	ElectricComponent->OnTurnOn.BindUObject(this, &ACockshot::OnTurnOn);
	ElectricComponent->OnTurnOff.BindUObject(this, &ACockshot::OnTurnOff);
}

void ACockshot::BeginPlay()
{
	Super::BeginPlay();
	Button = nullptr;
}

FVector ACockshot::GetPlace(float Percent) const
{
	return FVector(FMath::Lerp(Zone.Min.X, Zone.Max.X, Percent), (Zone.Min.Y + Zone.Max.Y) * 0.5f, Zone.Max.Z);
}

bool ACockshot::MoveTo(const FVector& Target, float DeltaSeconds)
{
	const FVector Delta = Target - GetActorLocation();
	const float Step = DeltaSeconds * MoveData.Speed;
	if (Delta.Size() <= Step || MoveData.Speed == 0.0f)
	{
		return true;
	}
	SetActorLocation(GetActorLocation() + Delta.GetSafeNormal() * Step);
	return false;
}

void ACockshot::OnTurnOn()
{
	if (State != CS_None)
	{
		return;
	}

	for (AElectric* Parent : ElectricComponent->ElectricParents)
	{
		Button = Cast<ARifleButton>(Parent);
		if (Button)
		{
			break;
		}
	}
	if (!Button)
	{
		return;
	}

	Zone = (MoveData.BackNumber == 0 ? Button->Back1Zone : Button->Back2Zone)->Bounds.GetBox();
	State = CS_Show;
	Blend = 0.0f;

	// Hidden: the upper edge of the target at the upper edge of the zone
	const FBox Box = GetRootPrimitive()->Bounds.GetBox().ShiftBy(-GetActorLocation());
	const FVector Place = GetPlace(MoveData.ShowPercent);
	SetActorLocation(FVector(Place.X - Box.GetCenter().X, Place.Y - Box.GetCenter().Y, Place.Z - Box.Max.Z));
	FromLocation = GetActorLocation();
	Height = Box.Max.Z - Box.Min.Z;
}

void ACockshot::OnTurnOff()
{
	if (State != CS_None && State != CS_Die)
	{
		State = CS_Die;
		Blend = 0.0f;
		FromRotation = GetActorRotation();
	}
}

void ACockshot::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	if (State != CS_None && State != CS_Die && Cast<ABullet>(OtherActor))
	{
		ElectricComponent->bLocalElectricity = false;
		ElectricComponent->Update();
		if (Button && Button->Scoreboard)
		{
			Button->Scoreboard->SetScore(Button->Scoreboard->Score + 1);
		}
	}
}

void ACockshot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	switch (State)
	{
	case CS_Show:
		Blend += DeltaSeconds / ShowTime;
		if (Blend < 1.0f)
		{
			SetActorLocation(FMath::Lerp(FromLocation, GetPlace(MoveData.ShowPercent), Blend));
		}
		else if (MoveData.Stays.Num() > 0)
		{
			StayIndex = 0;
			State = CS_Move;
		}
		else
		{
			State = CS_Leave;
		}
		break;

	case CS_Move:
		if (MoveTo(GetPlace(MoveData.Stays[StayIndex].Percent), DeltaSeconds))
		{
			State = CS_Stay;
			StayTime = 0.0f;
		}
		break;

	case CS_Stay:
		StayTime += DeltaSeconds;
		if (StayTime >= MoveData.Stays[StayIndex].Time)
		{
			++StayIndex;
			State = StayIndex >= MoveData.Stays.Num() ? CS_Leave : CS_Move;
		}
		break;

	case CS_Leave:
		if (MoveTo(GetPlace(MoveData.HidePercent), DeltaSeconds))
		{
			FromLocation = GetActorLocation();
			State = CS_Hide;
			Blend = 0.0f;
		}
		break;

	case CS_Hide:
		Blend += DeltaSeconds / HideTime;
		if (Blend >= 1.0f)
		{
			Destroy();
		}
		else
		{
			SetActorLocation(FMath::Lerp(FromLocation, GetPlace(MoveData.HidePercent) - FVector(0.0f, 0.0f, Height), Blend));
		}
		break;

	case CS_Die:
		Blend += DeltaSeconds / DieTime;
		if (Blend >= 1.0f)
		{
			Destroy();
		}
		else
		{
			SetActorRotation(FMath::Lerp(FromRotation, FRotator(0.0f, 0.0f, -90.0f), Blend));
		}
		break;
	}
}
