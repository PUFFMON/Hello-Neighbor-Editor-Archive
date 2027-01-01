// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Board.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/DoorPart.h"
#include "Gameplay/Objects/Exit.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/NavLinks.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ADoor::ADoor()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Block);

	Part1StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part1StaticMeshComponent"));
	Part1StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Block);

	Part2StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part2StaticMeshComponent"));
	Part2StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Block);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Static;
	bCanChairLock = true;

	ActionComponent->OnAction.BindUObject(this, &ADoor::OnAction);
	HelperComponent->OnSaveState.AddUObject(this, &ADoor::SaveDoorState);
	HelperComponent->OnLoadState.AddUObject(this, &ADoor::LoadDoorState);
	HelperComponent->OnCompareState.AddUObject(this, &ADoor::CompareDoorState);
	HelperComponent->OnSaveGame.AddUObject(this, &ADoor::SerializeDoor);
	HelperComponent->OnLoadGame.AddUObject(this, &ADoor::SerializeDoor);
}

int32 ADoor::NumParts() const
{
	if (Part1StaticMeshComponent->StaticMesh && Part2StaticMeshComponent->StaticMesh)
	{
		return 2;
	}
	return Part1StaticMeshComponent->StaticMesh ? 1 : 0;
}

UStaticMeshComponent* ADoor::GetPart(int32 Part) const
{
	return Part == 0 ? Part1StaticMeshComponent : Part2StaticMeshComponent;
}

bool ADoor::IsPartClosed(int32 Part) const
{
	return PartState[Part] == DS_Closing || PartState[Part] == DS_Closed;
}

bool ADoor::AreAllClosed() const
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (PartState[i] != DS_Closed)
		{
			return false;
		}
	}
	return true;
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();

	bLocked = false;
	bBroken = false;
	bSosedHunting = false;
	NavTime = 2.0f;
	Sosed = ASosed::Get();
	for (int32 i = 0; i < NumParts(); ++i)
	{
		PartStartRotation[i] = GetPart(i)->GetRelativeTransform().Rotator();
		SetClosed(i);
	}
	UpdateNav();
	SaveDoorState(0);
	bLocked = true;
	UpdateLocked();
}

void ADoor::BeginDestroy()
{
	Super::BeginDestroy();

	NavLinks::DestroyValid(NavLinks);
}

void ADoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (NavTime >= 0.0f)
	{
		NavTime -= DeltaSeconds;
		if (NavTime < 0.0f)
		{
			for (ANavLinkProxy* Link : NavLinks)
			{
				UNavigationSystem::UpdateNavOctree(Link);
			}
		}
	}

	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (PartState[i] == DS_Closing)
		{
			PartBlend[i] -= DeltaSeconds * 2.0f;
			if (PartBlend[i] <= 0.0f)
			{
				SetClosed(i);
				continue;
			}
		}
		else if (PartState[i] == DS_Opening)
		{
			PartBlend[i] += DeltaSeconds * 2.0f;
			if (PartBlend[i] >= 1.0f)
			{
				SetOpened(i);
				continue;
			}
		}
		else
		{
			continue;
		}
		const FRotator Delta = (i == 0 ? Part1Data : Part2Data).DeltaRatation;
		GetPart(i)->SetRelativeRotation(PartStartRotation[i] + Delta.GetNormalized() * PartBlend[i]);
	}

	// While he hunts, the neighbour can go through a door with a chair in front of it
	if (Sosed && Sosed->IsHunting() != bSosedHunting)
	{
		bSosedHunting = !bSosedHunting;
		UpdateNav();
	}
}

static void SetPartBlocks(UPrimitiveComponent* Part, ECollisionResponse Response)
{
	Part->SetCollisionResponseToChannel(ECC_Sosed, Response);
	Part->SetCollisionResponseToChannel(ECC_Pawn, Response);
	Part->SetCollisionResponseToChannel(ECC_Human, Response);
}

void ADoor::SetClosed(int32 Part)
{
	SetPartBlocks(GetPart(Part), ECR_Block);
	PartState[Part] = DS_Closed;
	GetPart(Part)->SetRelativeRotation(PartStartRotation[Part]);
	PartBlend[Part] = 0.0f;
	UpdateNav();
}

void ADoor::SetOpened(int32 Part)
{
	PartState[Part] = DS_Open;
	GetPart(Part)->SetRelativeRotation(PartStartRotation[Part] + (Part == 0 ? Part1Data : Part2Data).DeltaRatation);
	PartBlend[Part] = 1.0f;
	UpdateNav();
}

void ADoor::Open(int32 Part)
{
	if (!IsPartClosed(Part))
	{
		return;
	}

	// An open door is never in the way
	SetPartBlocks(GetPart(Part), ECR_Ignore);
	PartState[Part] = DS_Opening;
	PlayItemSound(this, MoveSound, true, !bUsedBySosed);
	UpdateNav();
	if (CreakOpenSound.Sound)
	{
		PlayItemSound(this, CreakOpenSound, true, !bUsedBySosed);
	}
}

void ADoor::Close(int32 Part)
{
	if (IsPartClosed(Part))
	{
		return;
	}

	PartState[Part] = DS_Closing;
	UpdateNav();
	PlayItemSound(this, MoveSound, true, !bUsedBySosed);
	if (CreakCloseSound.Sound)
	{
		PlayItemSound(this, CreakCloseSound, true, !bUsedBySosed);
	}
}

void ADoor::CloseAll()
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		Close(i);
	}
}

void ADoor::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	bUsedBySosed = User && User->IsA(ASosed::StaticClass());

	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (HitComponent != GetPart(i))
		{
			continue;
		}

		if (!IsPartClosed(i))
		{
			Close(i);
		}
		else if (bLocked || Chair)
		{
			PlayItemSound(this, CantOpenSound, true, !bUsedBySosed);
		}
		else
		{
			Open(i);

			// A bucket above the door falls on the player and blurs the view
			AHuman* Human = Cast<AHuman>(User);
			if (Human)
			{
				for (TObjectIterator<ABucket> It; It; ++It)
				{
					if (It->IsActorInitialized() && It->Door == this)
					{
						It->FlatComponent->SetMode(EFlatMode::FM_Free);
						Human->EyeColorGamma = FVector(1.0f, 1.0f, 1.0f);
						Human->bEyeEffectReached = false;
						Human->bEyeEffect = 2;
						Human->EyeEffectTime = 3.0f;
						Human->EyeDepthOfFieldScale = 0.25f;
						break;
					}
				}
			}
		}
		break;
	}

	bUsedBySosed = false;
}

void ADoor::UpdateLocked()
{
	for (TObjectIterator<ABoard> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->Exit == this)
		{
			return;
		}
	}
	for (TObjectIterator<ALock> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->Door == this)
		{
			return;
		}
	}
	bLocked = false;
}

void ADoor::UpdateNav()
{
	if (!IsActorInitialized())
	{
		return;
	}

	if (!bBroken && bLocked)
	{
		NavLinks::DestroyAll(NavLinks);
	}
	else
	{
		if (NavLinks.Num() == 0)
		{
			for (int32 i = 0; i < NumParts(); ++i)
			{
				const FBox Box = GetPart(i)->Bounds.GetBox();
				const FVector Center = Box.GetCenter();
				const float Bottom = FMath::Min(Box.Min.Z, StaticMeshComponent->Bounds.Origin.Z - StaticMeshComponent->Bounds.BoxExtent.Z);
				ANavLinkProxy* Link = NavLinks::Spawn(this, StaticMeshComponent, FVector(Center.X, Center.Y, Bottom));
				Link->PointLinks[0].Left = FVector(0.0f, -60.0f, 15.0f);
				Link->PointLinks[0].Right = FVector(0.0f, 60.0f, 15.0f);
				Link->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
				NavLinks.Add(Link);
			}
		}

		// With a chair in front of it, the door only works from one side
		ENavLinkDirection::Type Direction = ENavLinkDirection::BothWays;
		if (!bBroken && Chair && !(Sosed && Sosed->IsHunting()))
		{
			Direction = bFrontal ? ENavLinkDirection::RightToLeft : ENavLinkDirection::LeftToRight;
		}
		for (ANavLinkProxy* Link : NavLinks)
		{
			Link->PointLinks[0].Direction = Direction;
		}
	}

	for (ANavLinkProxy* Link : NavLinks)
	{
		UNavigationSystem::UpdateNavOctree(Link);
	}
}

bool ADoor::IsFront(const FVector& Location) const
{
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw += bFrontal ? 90.0f : -90.0f;
	return FVector::DotProduct((Location - GetActorLocation()).GetSafeNormal(), Rotation.Vector()) > 0.0f;
}

FVector ADoor::GetCenterPoint() const
{
	return GetActorLocation() + GetActorRotation().RotateVector(DeltaCenterPoint);
}

void ADoor::HideBroken()
{
	if (!bBroken)
	{
		for (int32 i = 0; i < NumParts(); ++i)
		{
			GetPart(i)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			GetPart(i)->SetVisibility(false);
		}
		UpdateNav();
		bBroken = true;
	}
}

TArray<ADoorPart*> ADoor::Break()
{
	TArray<ADoorPart*> Pieces;
	if (!bBroken)
	{
		HideBroken();
		for (int32 i = 0; i < NumParts(); ++i)
		{
			UStaticMeshComponent* Part = GetPart(i);
			ADoorPart* Piece = GetWorld()->SpawnActor<ADoorPart>(Part->GetComponentLocation(), Part->GetComponentRotation());
			Piece->FlatComponent->bRemoveOnReset = true;
			Piece->StaticMeshComponent->SetStaticMesh(Part->StaticMesh);
			Piece->SetActorScale3D(FVector(0.95f));
			Pieces.Add(Piece);
		}
	}
	return Pieces;
}

void ADoor::SaveDoorState(int32 Slot)
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		bSavedClosed[Slot][i] = IsPartClosed(i);
	}
	bSavedBroken[Slot] = bBroken;
}

void ADoor::LoadDoorState(int32 Slot, bool bReset)
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		GetPart(i)->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		GetPart(i)->SetVisibility(true);
		if (bReset)
		{
			if (bSavedClosed[Slot][i])
			{
				SetClosed(i);
			}
			else
			{
				SetOpened(i);
			}
		}
		else if (bSavedClosed[Slot][i])
		{
			Close(i);
		}
		else
		{
			Open(i);
		}
	}

	if (!bSavedBroken[Slot])
	{
		bBroken = false;
	}
	else if (bReset)
	{
		HideBroken();
	}
	else
	{
		Break();
	}
}

void ADoor::CompareDoorState(int32 Slot, bool& bSame)
{
	for (int32 i = 0; bSame && i < NumParts(); ++i)
	{
		bSame = bSavedClosed[Slot][i] == IsPartClosed(i);
	}
}

void ADoor::SerializeDoor(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << bSavedClosed[Slot][0];
		Ar << bSavedClosed[Slot][1];
	}
}
