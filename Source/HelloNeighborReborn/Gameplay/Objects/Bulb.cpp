// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/BulbHolder.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ABulb::ABulb()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ElectricComponent->OnSetOn.BindUObject(this, &ABulb::OnSetOn);
	ElectricComponent->OnSetOff.BindUObject(this, &ABulb::OnSetOff);
	ApplyComponent->OnApply.BindUObject(this, &ABulb::OnApply);
	FlatComponent->OnModeChanged.AddUObject(this, &ABulb::OnModeChanged);
	HelperComponent->OnSaveState.AddUObject(this, &ABulb::SaveBulbState);
	HelperComponent->OnLoadState.AddUObject(this, &ABulb::LoadBulbState);
	HelperComponent->OnCompareState.AddUObject(this, &ABulb::CompareBulbState);
	HelperComponent->OnSaveGame.AddUObject(this, &ABulb::SaveBulbGame);
	HelperComponent->OnLoadGame.AddUObject(this, &ABulb::LoadBulbGame);
}

void ABulb::BeginPlay()
{
	Super::BeginPlay();

	SavedHolder[0] = BulbHolder;
}

void ABulb::OnSetOn()
{
	LightOn();
}

void ABulb::OnSetOff()
{
	LightOff();
}

bool ABulb::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ABulbHolder* HitHolder = Cast<ABulbHolder>(HitActor);
	if (HitHolder)
	{
		Connect(HitHolder);
		return true;
	}
	return false;
}

void ABulb::DisconnectHolders()
{
	for (int32 i = ElectricComponent->ElectricParents.Num() - 1; i >= 0; --i)
	{
		AElectric* Parent = ElectricComponent->ElectricParents[i];
		if (Parent && Parent->IsA(ABulbHolder::StaticClass()))
		{
			ElectricComponent->Disconnect(Parent);
		}
	}
}

void ABulb::Connect(ABulbHolder* NewHolder)
{
	DisconnectHolders();
	BulbHolder = NewHolder;
	if (BulbHolder)
	{
		PlaceOn(BulbHolder, BulbHolder->BulbDeltaLocation, BulbHolder->BulbDeltaRotation, true);
		ElectricComponent->Connect(BulbHolder);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ABulb::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	const bool bWasMounted = OldMode == EFlatMode::FM_Fixed || OldMode == EFlatMode::FM_Attached;
	const bool bMounted = NewMode == EFlatMode::FM_Fixed || NewMode == EFlatMode::FM_Attached;
	if (BulbHolder && bWasMounted && !bMounted)
	{
		DisconnectHolders();
		BulbHolder = nullptr;
	}
}

void ABulb::SaveBulbState(int32 Slot)
{
	SavedHolder[Slot] = BulbHolder;
}

void ABulb::LoadBulbState(int32 Slot, bool bReset)
{
	Connect(SavedHolder[Slot]);
}

void ABulb::CompareBulbState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = BulbHolder == SavedHolder[Slot];
	}
}

void ABulb::SaveBulbGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedHolder[0]);
	SaveActorName(Ar, SavedHolder[1]);
}

void ABulb::LoadBulbGame(FArchive& Ar)
{
	SavedHolder[0] = Cast<ABulbHolder>(LoadActorByName(Ar));
	SavedHolder[1] = Cast<ABulbHolder>(LoadActorByName(Ar));
}
