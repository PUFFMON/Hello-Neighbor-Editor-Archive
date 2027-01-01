// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ALockpick::ALockpick()
{
	bOneOff = false;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &ALockpick::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

bool ALockpick::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	ALock* pLock = Cast<ALock>(pTarget);
	AHuman* pHuman = Cast<AHuman>(pApplyMaker);
	if (!pLock)
	{
		return false;
	}
	if (pLock->GetDoor() && pLock->GetCodes().Contains(Code))
	{
		if (pHuman)
		{
			pHuman->OnApplyKey.Broadcast(this, pLock, true);
		}
		pLock->Open();
		if (bOneOff)
		{
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			return true;
		}
		// A normal key is not used up: true would take it out of the hand.
		return false;
	}
	if (pHuman)
	{
		pHuman->OnApplyKey.Broadcast(this, pLock, false);
	}
	return false;
}

void ALockpick::BeginPlay()
{
	Super::BeginPlay();
}

void ALockpick::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
