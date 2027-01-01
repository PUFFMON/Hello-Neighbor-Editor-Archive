// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tomato.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

ATomato::ATomato()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->OnHitDelegate.AddUObject(this, &ATomato::OnHit);
	FlatComponent->Type = EFlatType::FT_Physic;
	bTrash = false;
}

void ATomato::OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pHuman)
	{
		UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(RootComponent);
		if (normalImpulse.Size() / pPrimitive->GetBodyInstance()->GetBodyMass() < 100.0f)
		{
			return;
		}
		pHuman->Tomate(this);
		FlatComponent->SetMode(EFlatMode::FM_Delete);
	}
	else
	{
		UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(pActor->GetRootComponent());
		if (pPrimitive && pPrimitive->Mobility == EComponentMobility::Static)
		{
			const float fSpeed = (1.0f / GetPrimitiveComponent()->GetBodyInstance()->GetBodyMass()) * normalImpulse.Size();
			if (fSpeed > 100.0f)
			{
				SetTrash(true);
				FlatComponent->SetMode(EFlatMode::FM_Fixed);
			}
		}
	}
}

void ATomato::SetTrash(bool trashed)
{
	bTrash = trashed;
	StaticMeshComponent->SetStaticMesh(bTrash ? TrashMesh : TomatoMesh);
}
