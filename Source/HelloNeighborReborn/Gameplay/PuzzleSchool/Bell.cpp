// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Bell.h"
#include "Framework/Util.h"
#include "Gameplay/PuzzleSchool/Grave.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ABell::ABell()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &ABell::OnApply);
	DeltaLocation = FVector::ZeroVector;
	DeltaRotation = FRotator::ZeroRotator;
}

bool ABell::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	AGrave* pGrave = Cast<AGrave>(pTarget);
	if (!Cast<AHuman>(pApplyMaker) || !pGrave || pGrave->ActionBox != pComponent)
	{
		return false;
	}
	const FRotator Rotation = pGrave->GetActorRotation() + DeltaRotation;
	SetActorLocation(pGrave->GetActorLocation() + Rotation.RotateVector(DeltaLocation));
	SetActorRotation(Rotation);
	FlatComponent->SetMode(EFlatMode::FM_Hold);
	if (pGrave->LinkMechanic)
	{
		pGrave->LinkMechanic->SetGenerator(true);
		pGrave->LinkMechanic->GetElectricComponent()->SetLocalElectricity(true);
	}
	return true;
}

void ABell::BeginPlay()
{
	Super::BeginPlay();
}

void ABell::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
