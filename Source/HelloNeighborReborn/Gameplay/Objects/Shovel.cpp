#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Shovel.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Human/Human.h"

AShovel::AShovel()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &AShovel::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AShovel::BeginPlay()
{
	Super::BeginPlay();
}

void AShovel::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool AShovel::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (pActor->GetClass()->IsChildOf<AHuman>())
	{
		AGrave* pGrave = Cast<AGrave>(pTarget);
		if (pGrave && pGrave->Soil == pComponent)
		{
			pGrave->SoilDown();
		}
	}
	return false;
}