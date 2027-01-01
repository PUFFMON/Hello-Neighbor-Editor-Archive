#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Nailpuller.h"
#include "Gameplay/Objects/Nail.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ANailpuller::ANailpuller()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ANailpuller::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ANailpuller::BeginPlay()
{
	Super::BeginPlay();
}

void ANailpuller::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ANailpuller::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	ANail* pNail = Cast<ANail>(pFlat);
	if (pNail)
	{
		pNail->Empty();
		return false;
	}
	AWindow* pWindow = Cast<AWindow>(pFlat);
	if (pWindow && pWindow->bBoarded)
	{
		PlaySound(ActionSound, true, true, GetCenter());
		pWindow->SetBoarded(false);
	}
	return false;
}
