// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tomato.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

ATomato::ATomato()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	bTrash = false;


	FlatComponent->OnCollide.AddUObject(this, &ATomato::OnCollide);
	HelperComponent->OnSaveState.AddUObject(this, &ATomato::SaveTrashState);
	HelperComponent->OnLoadState.AddUObject(this, &ATomato::LoadTrashState);
	HelperComponent->OnCompareState.AddUObject(this, &ATomato::CompareTrashState);
	HelperComponent->OnSaveGame.AddUObject(this, &ATomato::SerializeTrash);
	HelperComponent->OnLoadGame.AddUObject(this, &ATomato::SerializeTrash);
}

void ATomato::BeginPlay()
{
	Super::BeginPlay();
	HelperComponent->SaveState(0);
}

void ATomato::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	if (!OtherActor)
	{
		return;
	}

	const float Speed = Impulse.Size() / GetRootPrimitive()->GetBodyInstance()->GetBodyMass();
	AHuman* Human = Cast<AHuman>(OtherActor);
	if (Human)
	{
		if (Speed >= 100.0f)
		{
			// Tomato in the eyes: red and blurred for three seconds
			Human->EyeColorGamma = FVector(1.0f, 0.7f, 0.7f);
			Human->EyeDepthOfFieldScale = 0.25f;
			Human->EyeEffectTime = 3.0f;
			Human->bEyeEffectReached = false;
			Human->bEyeEffect = 1;
			FlatComponent->SetMode(EFlatMode::FM_Fixed);
		}
		return;
	}

	const UPrimitiveComponent* OtherRoot = Cast<UPrimitiveComponent>(OtherActor->GetRootComponent());
	if (OtherRoot && OtherRoot->Mobility == EComponentMobility::Static && Speed > 100.0f)
	{
		// Sticks to the wall
		bTrash = true;
		StaticMeshComponent->SetStaticMesh(TrashMesh);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
}

void ATomato::SaveTrashState(int32 Slot)
{
	bSavedTrash[Slot] = bTrash;
}

void ATomato::LoadTrashState(int32 Slot, bool bReset)
{
	bTrash = bSavedTrash[Slot];
	StaticMeshComponent->SetStaticMesh(bTrash ? TrashMesh : TomatoMesh);
}

void ATomato::CompareTrashState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = bSavedTrash[Slot] == bTrash;
	}
}

void ATomato::SerializeTrash(FArchive& Ar)
{
	Ar << bSavedTrash[0];
	Ar << bSavedTrash[1];
}
