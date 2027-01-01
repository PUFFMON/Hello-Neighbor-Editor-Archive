// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Raven.h"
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
	Key = nullptr;
	GoAwayAnimation = nullptr;
	joinKey = false;
	goAway = false;
}

void ARaven::BeginPlay()
{
	Super::BeginPlay();
	joinKey = false;
}

void ARaven::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (Key)
	{
		if (!joinKey)
		{
			Key->GetFlatComponent()->SetMode(EFlatMode::FM_SosedHand);
			Key->GetPrimitiveComponent()->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("key"));
			joinKey = true;
		}
		if (Key->bHidden != bHidden)
		{
			Key->SetActorHiddenInGame(bHidden);
		}
		FCollisionQueryParams params;
		params.AddIgnoredActor(this);
		TArray<FOverlapResult> overlaps;
		GetWorld()->OverlapMultiByChannel(overlaps, GetActorLocation(), FQuat::Identity, ECC_GameTraceChannel2, FCollisionShape::MakeSphere(SphereComponent->GetUnscaledSphereRadius()), params);
		for (const FOverlapResult& Overlap : overlaps)
		{
			// Anything thrown at the raven makes it drop the key and fly away.
			AFlatActor* pObject = Cast<AFlatActor>(Overlap.GetActor());
			if (!pObject || pObject == Key || pObject->GetPrimitiveComponent()->GetPhysicsLinearVelocity().SizeSquared() <= 10000.0f)
			{
				continue;
			}
			Key->GetPrimitiveComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			Key->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
			Key = nullptr;
			goAway = true;
			SkeletalMeshComponent->PlayAnimation(GoAwayAnimation, false);
			break;
		}
	}
	if (goAway && !SkeletalMeshComponent->IsPlaying())
	{
		SetActorHiddenInGame(true);
		goAway = false;
	}
}

#if WITH_EDITOR
void ARaven::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("Key") && Key)
	{
		Key->GetPrimitiveComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		Key->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
	}
	Super::PreEditChange(e);
}

void ARaven::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("Key") && Key)
	{
		Key->GetFlatComponent()->SetMode(EFlatMode::FM_SosedHand);
		Key->GetPrimitiveComponent()->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("key"));
	}
	Super::PostEditChangeProperty(e);
}
#endif
