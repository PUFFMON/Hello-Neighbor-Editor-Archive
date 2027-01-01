#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bell.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Human/Human.h"

ABell::ABell()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ABell::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABell::BeginPlay()
{
	Super::BeginPlay();
}

void ABell::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ABell::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (!pActor->GetClass()->IsChildOf<AHuman>())
	{
		return false;
	}
	AGrave* pGrave = Cast<AGrave>(pTarget);
	if (!pGrave)
	{
		return false;
	}
	if (pGrave->ActionBox != pComponent)
	{
		return false;
	}
	SetActorLocation(pGrave->GetActorLocation() + (pGrave->GetActorRotation() + DeltaRotation).RotateVector(DeltaLocation));
	SetActorRotation(pGrave->GetActorRotation() + DeltaRotation);
	FlatComponent->SetMode(EFlatMode::FM_Hold);
	pGrave->LinkMechanic->SetGenerator(true);
	pGrave->LinkMechanic->GetElectricComponent()->SetLight(true);
	return true;
}