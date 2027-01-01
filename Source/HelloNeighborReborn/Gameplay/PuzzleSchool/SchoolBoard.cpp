// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/SchoolBoard.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/BoardMagnet.h"
#include "Gameplay/Objects/Dummy.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/PuzzleSchool/Rifle.h"

ASchoolBoard::ASchoolBoard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;

	BoardZone = CreateDefaultSubobject<UBoxComponent>(TEXT("BoardZone"));
	BoardZone->AttachTo(StaticMeshComponent);
	BoardZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoardZone->SetCollisionResponseToChannel(ECC_Human, ECR_Overlap);
	BoardZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	DropZone = CreateDefaultSubobject<UBoxComponent>(TEXT("DropZone"));
	DropZone->AttachTo(StaticMeshComponent);
	DropZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DropZone->SetCollisionResponseToChannel(ECC_Human, ECR_Overlap);
	DropZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	TeacherZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TeacherZone"));
	TeacherZone->AttachTo(StaticMeshComponent);
	TeacherZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TeacherZone->SetCollisionResponseToChannel(ECC_Human, ECR_Overlap);
	TeacherZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	Slot1 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot1"));
	Slot1->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot1->AttachTo(StaticMeshComponent);

	Slot2 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot2"));
	Slot2->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot2->AttachTo(StaticMeshComponent);

	Slot3 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot3"));
	Slot3->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot3->AttachTo(StaticMeshComponent);
	FlatComponent->Type = EFlatType::FT_Static;

	FlatComponent->OnCollide.AddUObject(this, &ASchoolBoard::OnCollide);
}

static void OverlapBox(const UWorld* World, const UPrimitiveComponent* Component, const AActor* IgnoredActor, TArray<FOverlapResult>& OutOverlaps)
{
	FCollisionQueryParams Params;
	if (IgnoredActor)
	{
		Params.AddIgnoredActor(IgnoredActor);
	}
	World->OverlapMultiByChannel(OutOverlaps, Component->Bounds.Origin, FQuat::Identity, ECC_PhysicsBody, FCollisionShape::MakeBox(Component->Bounds.BoxExtent), Params);
}

void ASchoolBoard::BeginPlay()
{
	Super::BeginPlay();
	Unknown_470 = 0;
	Human = AHuman::Get();
	bDummy = false;
	DummyTime = FMath::FRand();
}

bool ASchoolBoard::HasMagnet(const UBoxComponent* Slot, const FString& Key) const
{
	TArray<FOverlapResult> Overlaps;
	OverlapBox(GetWorld(), Slot, nullptr, Overlaps);
	for (const FOverlapResult& Overlap : Overlaps)
	{
		const ABoardMagnet* Magnet = Cast<ABoardMagnet>(Overlap.GetActor());
		if (Magnet && Magnet->Key == Key)
		{
			return true;
		}
	}
	return false;
}

bool ASchoolBoard::IsSolved() const
{
	return HasMagnet(Slot1, Slot1Key) && HasMagnet(Slot2, Slot2Key) && HasMagnet(Slot3, Slot3Key) && !FindFirstActor<ARifle>();
}

void ASchoolBoard::GiveReward()
{
	FVector Eyes;
	FRotator View;
	Human->GetActorEyesViewPoint(Eyes, View);
	GetWorld()->SpawnActor<AFlatActor>(RewardClass, Eyes + View.Vector() * 20.0f + FVector(0.0f, 0.0f, 40.0f), FRotator::ZeroRotator);
}

void ASchoolBoard::ThrowPaper()
{
	for (int32 Index = 0; Index < Papers.Num() && Papers.Num() > 15;)
	{
		AChildPapep* Paper = Papers[Index];
		if (!Paper || Paper->IsPendingKill())
		{
			Papers.RemoveAt(Index);
		}
		else if (Paper->FlatComponent->Mode == EFlatMode::FM_Free)
		{
			Paper->Destroy();
			Papers.RemoveAt(Index);
		}
		else
		{
			++Index;
		}
	}

	Time = FMath::FRandRange(0.25f, 0.75f);
	if (Drops.Num() == 0)
	{
		return;
	}
	const FPaperDropData& Drop = Drops[FMath::Rand() % Drops.Num()];
	AFlatActor* Item = GetWorld()->SpawnActor<AFlatActor>(Drop.Class, FVector(0.0f, 0.0f, -3000.0f), FRotator::ZeroRotator);
	if (!Item)
	{
		return;
	}

	Item->SetActorLocation(FMath::RandPointInBox(DropZone->Bounds.GetBox()));
	Item->FlatComponent->Restore = EFlatRestore::FR_Default;
	const FVector Target = FMath::RandPointInBox(BoardZone->Bounds.GetBox().ExpandBy(-50.0f)) + FVector(0.0f, 0.0f, 300.0f);
	const FVector Direction = (Target - Item->GetActorLocation()).GetSafeNormal();
	Item->GetRootPrimitive()->SetPhysicsLinearVelocity(Direction * Drop.Speed);
	Item->SetActorRotation(FRotator(0.0f, Direction.Rotation().Yaw, 0.0f));
	if (Item->GetClass() != *RewardClass)
	{
		Papers.Add(Cast<AChildPapep>(Item));
	}
}

void ASchoolBoard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Time -= DeltaSeconds;
	if (Time <= 0.0f && Human)
	{
		if (IsSolved())
		{
			GiveReward();
		}
		else if (BoardZone->IsOverlappingActor(Human) && !bDummy)
		{
			const FVector ToBoard = (BoardZone->Bounds.Origin - DropZone->Bounds.Origin).GetSafeNormal();
			if (FVector::DotProduct(ToBoard, Human->GetActorRotation().Vector()) > 0.75f)
			{
				ThrowPaper();
			}
		}
	}

	DummyTime -= DeltaSeconds;
	if (DummyTime <= 0.0f)
	{
		// Stays below 0, so from now on it looks in every frame
		DummyTime = FMath::Fmod(DummyTime, 1.0f);
		bDummy = false;
		TArray<FOverlapResult> Overlaps;
		OverlapBox(GetWorld(), TeacherZone, nullptr, Overlaps);
		for (const FOverlapResult& Overlap : Overlaps)
		{
			if (Cast<ADummy>(Overlap.GetActor()))
			{
				bDummy = true;
				break;
			}
		}
	}
}

void ASchoolBoard::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	// A hard hit makes the magnets fall off
	UPrimitiveComponent* Root = GetRootPrimitive();
	const FBodyInstance* Body = Root->GetBodyInstance();
	if (!Body || Impulse.Size() / Body->GetBodyMass() < 100.0f)
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	OverlapBox(GetWorld(), Root, this, Overlaps);
	for (const FOverlapResult& Overlap : Overlaps)
	{
		ABoardMagnet* Magnet = Cast<ABoardMagnet>(Overlap.GetActor());
		if (Magnet && Magnet->FlatComponent->Mode == EFlatMode::FM_Fixed)
		{
			Magnet->FlatComponent->SetMode(EFlatMode::FM_Free);
		}
	}
}
