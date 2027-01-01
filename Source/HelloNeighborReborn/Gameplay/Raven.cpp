#include "HelloNeighborReborn.h"
#include "Gameplay/Raven.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ARaven::ARaven()
{
	PrimaryActorTick.bCanEverTick = true;
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetSphereRadius(40.0f);
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	RootComponent = SphereComponent;
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ARaven::BeginPlay()
{
	Super::BeginPlay();
	m_bKeyAttached = false;
	m_bGoingAway = false;
}

void ARaven::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Key)
	{
		if (!m_bKeyAttached)
		{
			Key->GetFlatComponent()->SetMode(EFlatMode::FM_SosedHand);
			Key->GetPrimitiveComponent()->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("key"));
			m_bKeyAttached = true;
		}
		if (Key->bHidden != bHidden)
		{
			Key->SetActorHiddenInGame(bHidden);
		}
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		FCollisionShape Shape = FCollisionShape::MakeSphere(SphereComponent->GetUnscaledSphereRadius());
		TArray<FOverlapResult> Overlaps;
		if (GetWorld()->OverlapMultiByChannel(Overlaps, GetActorLocation(), FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, Shape, Params))
		{
			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				if (Overlaps[i].GetActor() && Overlaps[i].GetActor()->GetClass()->IsChildOf<AFlatActor>())
				{
					AFlatActor* pFlat = Cast<AFlatActor>(Overlaps[i].GetActor());
					if (pFlat != Key && pFlat->GetPrimitiveComponent()->GetPhysicsLinearVelocity().Size() > 100.0f)
					{
						Key->GetPrimitiveComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
						Key->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
						Key = nullptr;
						m_bGoingAway = true;
						SkeletalMeshComponent->PlayAnimation(GoAwayAnimation, false);
						break;
					}
				}
			}
		}
	}
	if (m_bGoingAway && !SkeletalMeshComponent->IsPlaying())
	{
		SetActorHiddenInGame(true);
		m_bGoingAway = false;
	}
}