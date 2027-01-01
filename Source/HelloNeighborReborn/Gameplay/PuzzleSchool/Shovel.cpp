// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Shovel.h"
#include "Framework/Util.h"
#include "Gameplay/PuzzleSchool/Grave.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

AShovel::AShovel()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &AShovel::OnApply);
}

bool AShovel::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	AGrave* pGrave = Cast<AGrave>(pTarget);
	if (Cast<AHuman>(pApplyMaker) && pGrave && pGrave->Soil == pComponent)
	{
		pGrave->SoilDown();
	}
	return false;
}

void AShovel::BeginPlay()
{
	Super::BeginPlay();
}

void AShovel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
