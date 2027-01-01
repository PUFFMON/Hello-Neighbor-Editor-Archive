// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Spider.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Stand.h"

ASpider::ASpider()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	state = ES_AUTO;
	pStand = nullptr;
	partIndex = -1;
}

void ASpider::BeginPlay()
{
	Super::BeginPlay();
	state = ES_AUTO;
	pStand = nullptr;
	pHuman = AHuman::FindHuman();
}

void ASpider::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_AUTO)
	{
		state = ES_NONE;
		Charge();
	}
	else if (state == ES_CHARGED)
	{
		if (!pStand || !pHuman)
		{
			return;
		}
		const bool bOpening = partIndex < 0 ? pStand->IsOpening() : pStand->IsOpening(partIndex);
		if (bOpening && FVector::Dist(GetActorLocation(), pHuman->GetActorLocation()) < pHuman->ActiveDistance)
		{
			PlaySound(AttackSound, true, true, pHuman->GetActorLocation());
			state = ES_ATTACK;
			FlatComponent->SetMode(EFlatMode::FM_Hold);
			pHuman->Stun(4.0f);
		}
	}
	else if (state == ES_ATTACK && pHuman)
	{
		// Jumps at the player's face.
		const FVector location = GetActorLocation();
		const FVector dir = pHuman->GetCameraPosition() - location;
		const float localSpeed = DeltaTime * 500.0f;
		if (dir.Size() <= localSpeed)
		{
			SetActorLocation(pHuman->GetCameraPosition() + pHuman->GetCameraRotation().Vector() * pHuman->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f);
			state = ES_NONE;
			FlatComponent->SetMode(EFlatMode::FM_Free);
			GetPrimitiveComponent()->SetPhysicsLinearVelocity(FVector::ZeroVector);
		}
		else
		{
			SetActorLocation(location + dir.GetSafeNormal() * localSpeed);
		}
	}
}

void ASpider::Charge()
{
	state = ES_NONE;
	pStand = nullptr;
	const FBoxSphereBounds bounds = GetPrimitiveComponent()->Bounds;
	const FCollisionShape shape = FCollisionShape::MakeBox(bounds.BoxExtent);
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	TArray<FOverlapResult> overlaps;
	GetWorld()->OverlapMultiByChannel(overlaps, bounds.Origin, FQuat::Identity, ECC_GameTraceChannel2, shape, params);
	for (int32 i = 0; i < overlaps.Num(); ++i)
	{
		AStand* pFound = Cast<AStand>(overlaps[i].GetActor());
		if (!pFound)
		{
			continue;
		}
		state = ES_CHARGED;
		pStand = pFound;
		partIndex = -1;
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		for (int32 j = 0; j < pStand->GetPartsCount(); ++j)
		{
			if (pStand->GetPartComponent(j)->OverlapComponent(bounds.Origin, FQuat::Identity, shape))
			{
				partIndex = j;
				break;
			}
		}
		break;
	}
}
