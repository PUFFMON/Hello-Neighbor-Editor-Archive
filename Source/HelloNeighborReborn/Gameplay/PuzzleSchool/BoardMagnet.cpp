#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/BoardMagnet.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/PuzzleSchool/SchoolBoard.h"

ABoardMagnet::ABoardMagnet()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ABoardMagnet::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABoardMagnet::BeginPlay()
{
	Super::BeginPlay();
}

void ABoardMagnet::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ABoardMagnet::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pHuman)
	{
		FVector Location = pHuman->GetCameraLocation();
		FRotator Rotation = pHuman->GetCameraRotation();
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(pHuman);
		Params.AddIgnoredActor(this);
		if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Location + Rotation.Vector() * pHuman->PassiveDistance, ECC_PhysicsBody, Params) && Hit.GetActor() && Cast<ASchoolBoard>(Hit.GetActor()))
		{
			FRotator NormalRotation = Hit.ImpactNormal.ToOrientationRotator();
			SetActorRotation(FRotator(NormalRotation.Pitch, NormalRotation.Yaw - 90.0f, NormalRotation.Roll + 90.0f));
			SetActorLocation(Hit.ImpactPoint - Hit.ImpactNormal * 3.0f);
			FlatComponent->SetMode(EFlatMode::FM_Fixed);
			return true;
		}
	}
	return false;
}
