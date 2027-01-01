// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleTube.h"
#include "Gameplay/PuzzleSchool/Bullet.h"

ARifleTube::ARifleTube()
{
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	RootComponent = SkeletalMeshComponent;

	DangerZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DangerZoneBox"));
	DangerZoneBox->AttachTo(SkeletalMeshComponent);
	DangerZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	OutZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OutZoneBox"));
	OutZoneBox->AttachTo(SkeletalMeshComponent);
	OutZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	InZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("InZoneBox"));
	InZoneBox->AttachTo(SkeletalMeshComponent);
	InZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Movable;
}

/** Moves the item so that its middle lies here. */
static void SetItemCenter(AFlatActor* Item, const FVector& Center)
{
	Item->SetActorLocation(Center + Item->GetActorLocation() - Item->GetRootPrimitive()->Bounds.Origin);
}

/** Grows or shrinks the item by Step. */
static void AddItemScale(AFlatActor* Item, const FVector& Direction, float Step)
{
	Item->SetActorScale3D(Item->GetActorScale3D() + Direction * Step);
}

void ARifleTube::BeginPlay()
{
	Super::BeginPlay();
	CheckTime = FMath::FRand() * 0.5f;
}

void ARifleTube::PlayTubeAnimation(UAnimationAsset* Animation)
{
	SkeletalMeshComponent->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	SkeletalMeshComponent->PlayAnimation(Animation, false);
}

void ARifleTube::GiveAward(TSubclassOf<AFlatActor> AwardClass)
{
	AFlatActor* Item = AwardClass ? GetWorld()->SpawnActor<AFlatActor>(AwardClass) : nullptr;
	if (!Item)
	{
		return;
	}

	Item->SetActorScale3D(FVector::ZeroVector);
	SetItemCenter(Item, OutZoneBox->Bounds.Origin);
	Item->FlatComponent->SetMode(EFlatMode::FM_Fixed);
	FTubeAward Award;
	Award.State = 0;
	Award.Item = Item;
	Award.Time = 0.875f;
	Awards.Add(Award);
	PlayTubeAnimation(AnimationAward);
}

bool ARifleTube::TickReturn(FTubeReturn& Return, float DeltaSeconds)
{
	AFlatActor* Item = Return.Item;
	if (!Item || Item->IsPendingKill())
	{
		return true;
	}

	const float ScaleStep = DeltaSeconds * 10.0f;
	switch (Return.State)
	{
	case 0:
		{
			const FVector Target = InZoneBox->Bounds.Origin;
			const FVector Delta = Target - Item->GetRootPrimitive()->Bounds.Origin;
			const float Step = DeltaSeconds * 1000.0f;
			if (Delta.Size() <= Step)
			{
				Return.Scale = Item->GetActorScale3D();
				Return.State = 1;
				SetItemCenter(Item, Target);
			}
			else
			{
				Item->SetActorLocation(Item->GetActorLocation() + Delta.GetSafeNormal() * Step);
			}
		}
		break;

	case 1:
		if (Item->GetActorScale3D().Size() <= ScaleStep)
		{
			Return.State = 2;
			Return.Time = 0.75f;
			PlayTubeAnimation(AnimationReturn);
		}
		else
		{
			AddItemScale(Item, Item->GetActorScale3D().GetSafeNormal(), -ScaleStep);
			SetItemCenter(Item, InZoneBox->Bounds.Origin);
		}
		break;

	case 2:
		Return.Time -= DeltaSeconds;
		if (Return.Time <= 0.0f)
		{
			Return.State = 3;
			SetItemCenter(Item, OutZoneBox->Bounds.Origin);
		}
		break;

	case 3:
		{
			const FVector Delta = Return.Scale - Item->GetActorScale3D();
			if (Delta.Size() <= ScaleStep)
			{
				Item->SetActorScale3D(Return.Scale);
				Item->FlatComponent->SetMode(EFlatMode::FM_Free);
				return true;
			}
			AddItemScale(Item, Delta.GetSafeNormal(), ScaleStep);
			SetItemCenter(Item, OutZoneBox->Bounds.Origin);
		}
		break;
	}
	return false;
}

bool ARifleTube::TickAward(FTubeAward& Award, float DeltaSeconds)
{
	AFlatActor* Item = Award.Item;
	if (!Item || Item->IsPendingKill())
	{
		return true;
	}

	if (Award.State == 0)
	{
		Award.Time -= DeltaSeconds;
		if (Award.Time <= 0.0f)
		{
			Award.State = 1;
		}
		return false;
	}

	const FVector Delta = FVector(1.0f, 1.0f, 1.0f) - Item->GetActorScale3D();
	const float ScaleStep = DeltaSeconds * 10.0f;
	if (Delta.Size() <= ScaleStep)
	{
		Item->SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
		Item->FlatComponent->SetMode(EFlatMode::FM_Free);
		return true;
	}
	AddItemScale(Item, Delta.GetSafeNormal(), ScaleStep);
	SetItemCenter(Item, OutZoneBox->Bounds.Origin);
	return false;
}

void ARifleTube::CheckDangerZone()
{
	const FBox Box = DangerZoneBox->Bounds.GetBox();
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, Box.GetCenter(), FQuat::Identity, ECC_PhysicsBody, FCollisionShape::MakeBox(Box.GetExtent()));
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AFlatActor* Item = Cast<AFlatActor>(Overlap.GetActor());
		if (Item && !Item->IsA(ABullet::StaticClass()) && Item->FlatComponent->Type == EFlatType::FT_Physic && Item->FlatComponent->Mode == EFlatMode::FM_Free)
		{
			FTubeReturn Return;
			FMemory::Memzero(Return);
			Return.Item = Item;
			Returns.Add(Return);
			Item->FlatComponent->SetMode(EFlatMode::FM_Fixed);
		}
	}
}

void ARifleTube::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (int32 Index = Returns.Num() - 1; Index >= 0; --Index)
	{
		if (TickReturn(Returns[Index], DeltaSeconds))
		{
			Returns.RemoveAt(Index);
		}
	}
	for (int32 Index = Awards.Num() - 1; Index >= 0; --Index)
	{
		if (TickAward(Awards[Index], DeltaSeconds))
		{
			Awards.RemoveAt(Index);
		}
	}

	CheckTime -= DeltaSeconds;
	if (CheckTime <= 0.0f)
	{
		CheckTime += 0.5f;
		CheckDangerZone();
	}
}
