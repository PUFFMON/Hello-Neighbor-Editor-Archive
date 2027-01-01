// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Fork.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Device.h"
#include "Gameplay/Objects/ForkSegment.h"
#include "Gameplay/Objects/Socket.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "CableComponent.h"

AFork::AFork()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	CableComponent = CreateDefaultSubobject<UCableComponent>(TEXT("CableComponent"));
	CableComponent->CableWidth = 3.0f;

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));

	ConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("ConstraintComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &AFork::OnApply);
	FlatComponent->OnModeChanged.AddUObject(this, &AFork::OnModeChanged);
	HelperComponent->OnSaveState.AddUObject(this, &AFork::SaveForkState);
	HelperComponent->OnLoadState.AddUObject(this, &AFork::LoadForkState);
	HelperComponent->OnCompareState.AddUObject(this, &AFork::CompareForkState);
	HelperComponent->OnSaveGame.AddUObject(this, &AFork::SaveForkGame);
	HelperComponent->OnLoadGame.AddUObject(this, &AFork::LoadForkGame);
}

void AFork::BeginPlay()
{
	Super::BeginPlay();

	SavedSocket[0] = Socket;
}

void AFork::BeginDestroy()
{
	Super::BeginDestroy();

	for (AForkSegment* Segment : CableActors)
	{
		if (Segment && Segment->IsValidLowLevel() && !Segment->IsPendingKill())
		{
			Segment->Destroy();
		}
	}
	CableActors.Empty();
}

void AFork::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The cable is too short: the plug is pulled out
	if (FlatComponent->Mode == EFlatMode::FM_Fixed && ChildElectric
		&& FVector::Dist(GetActorLocation(), ChildElectric->GetActorLocation()) > CableComponent->CableLength)
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

bool AFork::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ASocket* HitSocket = Cast<ASocket>(HitActor);
	if (HitSocket)
	{
		Connect(HitSocket);
		return true;
	}
	return false;
}

void AFork::Connect(ASocket* NewSocket)
{
	for (int32 i = ElectricComponent->ElectricParents.Num() - 1; i >= 0; --i)
	{
		AElectric* Parent = ElectricComponent->ElectricParents[i];
		if (Parent && Parent->IsA(ASocket::StaticClass()))
		{
			ElectricComponent->Disconnect(Parent);
		}
	}

	FlatComponent->SetMode(EFlatMode::FM_Free);
	Socket = NewSocket;
	if (Socket)
	{
		PlaceOn(Socket, Socket->ForkDeltaLocation, Socket->ForkDeltaRotation, true);
		ElectricComponent->Connect(Socket);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
}

void AFork::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	if (NewMode == EFlatMode::FM_Attached)
	{
		// The plug lies on its device: lay the cable from the device to the plug and let it move with the device
		if (ChildElectric)
		{
			const FVector Location = GetActorLocation();
			const FVector Distance = Location - ChildElectric->GetActorLocation();
			const int32 Count = CableActors.Num();
			for (int32 i = 1; i < Count; ++i)
			{
				CableActors[i]->SetActorLocation(Location - Distance * (1.0f - (float)i / Count));
			}
			for (AForkSegment* Segment : CableActors)
			{
				Segment->SphereComponent->SetSimulatePhysics(false);
				Segment->SphereComponent->AttachTo(ChildElectric->GetRootPrimitive(), NAME_None, EAttachLocation::KeepWorldPosition);
			}
		}
	}
	else
	{
		for (AForkSegment* Segment : CableActors)
		{
			Segment->SphereComponent->DetachFromParent(false, true);
			Segment->SphereComponent->SetSimulatePhysics(true);
		}
		if (NewMode == EFlatMode::FM_Fixed)
		{
			return;
		}
	}

	while (ElectricComponent->ElectricParents.Num() > 0)
	{
		ElectricComponent->Disconnect(ElectricComponent->ElectricParents[0]);
	}
}

void AFork::SaveForkState(int32 Slot)
{
	SavedSocket[Slot] = Socket;
}

void AFork::LoadForkState(int32 Slot, bool bReset)
{
	Connect(SavedSocket[Slot]);
}

void AFork::CompareForkState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = Socket == SavedSocket[Slot];
	}
}

void AFork::SaveForkGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedSocket[0]);
	SaveActorName(Ar, SavedSocket[1]);
}

void AFork::LoadForkGame(FArchive& Ar)
{
	SavedSocket[0] = Cast<ASocket>(LoadActorByName(Ar));
	SavedSocket[1] = Cast<ASocket>(LoadActorByName(Ar));
}
