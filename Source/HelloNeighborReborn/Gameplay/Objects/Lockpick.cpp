#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ALockpick::ALockpick()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ALockpick::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
	bOneOff = false;
}

void ALockpick::BeginPlay()
{
	Super::BeginPlay();
}

void ALockpick::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ALockpick::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	ALock* pLock = Cast<ALock>(pTarget);
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pLock)
	{
		if (pLock->m_pDoor && pLock->m_Codes.Find(Code) >= 0)
		{
			if (pHuman)
			{
				pHuman->OnUseLockpick.Broadcast(this, pLock, true);
			}
			pLock->Open();
			if (!bOneOff)
			{
				return false;
			}
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			return true;
		}
		if (pHuman)
		{
			pHuman->OnUseLockpick.Broadcast(this, pLock, false);
		}
	}
	return false;
}