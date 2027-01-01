// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/NavLinks.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "PhysicsEngine/DestructibleActor.h"

AWindow::AWindow()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	BoardMeshComponent1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent1"));
	BoardMeshComponent1->AttachTo(StaticMeshComponent);
	BoardMeshComponent1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent1->SetVisibility(false);

	BoardMeshComponent2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent2"));
	BoardMeshComponent2->AttachTo(StaticMeshComponent);
	BoardMeshComponent2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent2->SetVisibility(false);

	BoardMeshComponent3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent3"));
	BoardMeshComponent3->AttachTo(StaticMeshComponent);
	BoardMeshComponent3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent3->SetVisibility(false);

	GlassMeshComponent1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent1"));
	GlassMeshComponent1->AttachTo(StaticMeshComponent);
	GlassMeshComponent1->SetCanEverAffectNavigation(false);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	GlassMeshComponent2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent2"));
	GlassMeshComponent2->AttachTo(StaticMeshComponent);
	GlassMeshComponent2->SetCanEverAffectNavigation(false);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	GlassMeshComponent3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent3"));
	GlassMeshComponent3->AttachTo(StaticMeshComponent);
	GlassMeshComponent3->SetCanEverAffectNavigation(false);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Movable;
	bCrashed1 = false;
	bCrashed2 = false;
	bCrashed3 = false;
	bBoarded = false;

	HelperComponent->OnSaveState.AddUObject(this, &AWindow::SaveWindowState);
	HelperComponent->OnLoadState.AddUObject(this, &AWindow::LoadWindowState);
	HelperComponent->OnCompareState.AddUObject(this, &AWindow::CompareWindowState);
	HelperComponent->OnSaveGame.AddUObject(this, &AWindow::SerializeWindow);
	HelperComponent->OnLoadGame.AddUObject(this, &AWindow::SerializeWindow);
}

UStaticMeshComponent* AWindow::GetPane(int32 Pane) const
{
	switch (Pane)
	{
	case 0: return GlassMeshComponent1;
	case 1: return GlassMeshComponent2;
	default: return GlassMeshComponent3;
	}
}

void AWindow::BeginPlay()
{
	Super::BeginPlay();

	Sosed = ASosed::Get();
	bNoNavLinks = true;
	SaveWindowState(0);
}

void AWindow::BeginDestroy()
{
	Super::BeginDestroy();

	NavLinks::DestroyValid(NavLinks);
}

void AWindow::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (auto* Node = RecentHits.GetHead(); Node;)
	{
		auto* Next = Node->GetNextNode();
		Node->GetValue().Time += DeltaSeconds;
		if (Node->GetValue().Time > 0.7f)
		{
			RecentHits.RemoveNode(Node);
		}
		Node = Next;
	}

	if (Sosed)
	{
		const bool bNeedLinks = Sosed->IsHunting() && !bBoarded;
		if (bNeedLinks && bNoNavLinks)
		{
			bNoNavLinks = false;
			SpawnNavLinks();
		}
		else if (!bNeedLinks && !bNoNavLinks)
		{
			bNoNavLinks = true;
			NavLinks::DestroyAll(NavLinks);
		}
	}
}

/** Floor under a point. Returns true if it is more than 300 below. */
static bool FindFloor(UWorld* World, const FVector& Start, FVector& OutFloor)
{
	FHitResult Hit;
	const bool bFar = !World->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody);
	if (bFar)
	{
		World->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, 999999.0f), ECC_PhysicsBody);
	}
	OutFloor = Hit.Location;
	return bFar;
}

void AWindow::SpawnNavLinks()
{
	for (int32 i = 0; i < 3; ++i)
	{
		UStaticMeshComponent* Pane = GetPane(i);
		if (!Pane->StaticMesh || Pane->Bounds.BoxExtent.Z * 2.0f <= 60.0f)
		{
			continue;
		}

		const FRotator Rotation = GetActorRotation();
		const FVector Out = FRotator(Rotation.Pitch, Rotation.Yaw + 90.0f, Rotation.Roll).Vector() * 65.0f;
		const FVector In = FRotator(Rotation.Pitch, Rotation.Yaw - 90.0f, Rotation.Roll).Vector() * 65.0f;
		FVector LeftFloor, RightFloor;
		const bool bLeftFar = FindFloor(GetWorld(), GetCenterPoint() + Out, LeftFloor);
		const bool bRightFar = FindFloor(GetWorld(), GetCenterPoint() + In, RightFloor);

		const FBoxSphereBounds& Frame = StaticMeshComponent->Bounds;
		ANavLinkProxy* Link = NavLinks::Spawn(this, Pane, FVector(Frame.Origin.X, Frame.Origin.Y, Frame.Origin.Z - Frame.BoxExtent.Z));
		FNavigationLink& PointLink = Link->PointLinks[0];
		const FTransform& LinkTransform = Link->GetRootComponent()->ComponentToWorld;
		PointLink.AreaClass = UNavArea_WindowLong::StaticClass();
		PointLink.Left = LinkTransform.InverseTransformPosition(LeftFloor);
		PointLink.Right = LinkTransform.InverseTransformPosition(RightFloor);
		// If it is high on one side, he only jumps down
		PointLink.Direction = !bLeftFar && !bRightFar ? ENavLinkDirection::BothWays
			: PointLink.Right.Z >= PointLink.Left.Z ? ENavLinkDirection::RightToLeft : ENavLinkDirection::LeftToRight;
		NavLinks.Add(Link);
	}
}

FVector AWindow::GetCenterPoint() const
{
	return GetActorLocation() + GetActorRotation().RotateVector(DeltaCenterPoint);
}

void AWindow::SetBoarded(bool bNewBoarded)
{
	bBoarded = bNewBoarded;
	UStaticMeshComponent* Boards[3] = { BoardMeshComponent1, BoardMeshComponent2, BoardMeshComponent3 };
	for (UStaticMeshComponent* Board : Boards)
	{
		Board->SetCollisionEnabled(bBoarded ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
		Board->SetVisibility(bBoarded);
	}
}

void AWindow::SetCrashed(int32 Pane, bool bNewCrashed, bool bBySosed)
{
	UDestructibleMesh* DestructibleMesh = nullptr;
	switch (Pane)
	{
	case 0: bCrashed1 = bNewCrashed; DestructibleMesh = GlassDestructibleMesh1; break;
	case 1: bCrashed2 = bNewCrashed; DestructibleMesh = GlassDestructibleMesh2; break;
	case 2: bCrashed3 = bNewCrashed; DestructibleMesh = GlassDestructibleMesh3; break;
	default: return;
	}

	UStaticMeshComponent* Glass = GetPane(Pane);
	if (!bNewCrashed)
	{
		Glass->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Glass->SetVisibility(true);
		return;
	}

	Glass->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Glass->SetVisibility(false);
	if (IsActorInitialized())
	{
		ADestructibleActor* Shards = GetWorld()->SpawnActor<ADestructibleActor>(Glass->GetComponentLocation(), Glass->GetComponentRotation());
		UDestructibleComponent* ShardsComponent = Shards->GetDestructibleComponent();
		ShardsComponent->SetDestructibleMesh(DestructibleMesh);
		ShardsComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		ShardsComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
		ShardsComponent->ApplyRadiusDamage(10000.0f, ShardsComponent->Bounds.Origin, 1000.0f, 1000.0f, true);
		PlayItemSound(this, Sound, true, !bBySosed);
	}
}

void AWindow::HitByItem(AFlatActor* Item, const FVector& Impulse, UPrimitiveComponent* HitComponent)
{
	if (Impulse.Size() <= 0.0f)
	{
		return;
	}
	for (auto* Node = RecentHits.GetHead(); Node; Node = Node->GetNextNode())
	{
		if (Node->GetValue().Item == Item)
		{
			return;
		}
	}

	const bool bCrashed[3] = { bCrashed1, bCrashed2, bCrashed3 };
	for (int32 i = 0; i < 3; ++i)
	{
		if (!bCrashed[i] && HitComponent == GetPane(i))
		{
			SetCrashed(i, true, false);
			FWindowHit NewHit;
			NewHit.Item = Item;
			NewHit.Time = 0.0f;
			RecentHits.AddTail(NewHit);
			return;
		}
	}
}

void AWindow::SaveWindowState(int32 Slot)
{
	bSavedBoarded[Slot] = bBoarded;
	bSavedCrashed1[Slot] = bCrashed1;
	bSavedCrashed2[Slot] = bCrashed2;
	bSavedCrashed3[Slot] = bCrashed3;
}

void AWindow::LoadWindowState(int32 Slot, bool bReset)
{
	SetBoarded(bSavedBoarded[Slot]);
	SetCrashed(0, bSavedCrashed1[Slot], false);
	SetCrashed(1, bSavedCrashed2[Slot], false);
	SetCrashed(2, bSavedCrashed3[Slot], false);
}

void AWindow::CompareWindowState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = bSavedBoarded[Slot] == bBoarded && bSavedCrashed1[Slot] == bCrashed1
			&& bSavedCrashed2[Slot] == bCrashed2 && bSavedCrashed3[Slot] == bCrashed3;
	}
}

void AWindow::SerializeWindow(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << bSavedBoarded[Slot];
		Ar << bSavedCrashed1[Slot];
		Ar << bSavedCrashed2[Slot];
		Ar << bSavedCrashed3[Slot];
	}
}
