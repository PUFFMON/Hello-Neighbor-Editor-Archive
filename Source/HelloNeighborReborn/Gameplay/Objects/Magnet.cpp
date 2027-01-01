// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Magnet.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AMagnet::AMagnet()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &AMagnet::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &AMagnet::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_PressOnly;
	FlatComponent->Type = EFlatType::FT_Physic;
	Distance = 400.0f;
	Angle = 30.0f;
}

void AMagnet::BeginPlay()
{
	Super::BeginPlay();
	pHuman = nullptr;
}

void AMagnet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!InteractiveComponent->bInteract || !pHuman)
	{
		return;
	}
	for (int32 i = 0; i < attractions.Num(); ++i)
	{
		attractions[i].speed = FMath::Min(attractions[i].speed + DeltaTime * 8000.0f, 4000.0f);
		AFlatActor* pObject = attractions[i].pObject;
		const float step = DeltaTime * attractions[i].speed;
		const FVector direction = (pObject->GetActorLocation() - GetCenter()).GetSafeNormal();
		const FVector target = direction * pObject->GetRootComponent()->Bounds.SphereRadius * 0.33f + GetCenter();
		const FVector delta = target - pObject->GetActorLocation();
		if (delta.Size() <= step)
		{
			pObject->SetActorLocation(target);
			pObject->AttacherComponent->AttachTo(this);
			attacheds.Add(attractions[i]);
			attractions.RemoveAt(i);
			--i;
		}
		else
		{
			pObject->SetActorLocation(pObject->GetActorLocation() + delta.GetSafeNormal() * step);
		}
	}
	if (attractions.Num() + attacheds.Num() >= 1)
	{
		return;
	}
	TArray<FOverlapResult> overlaps;
	FCollisionQueryParams OverlapParams;
	OverlapParams.AddIgnoredActor(this);
	if (!GetWorld()->OverlapMultiByChannel(overlaps, GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(Distance), OverlapParams))
	{
		return;
	}
	for (int32 i = 0; i < overlaps.Num() && attractions.Num() + attacheds.Num() < 1; ++i)
	{
		if (!overlaps[i].GetActor())
		{
			continue;
		}
		AFlatActor* pObject = Cast<AFlatActor>(overlaps[i].GetActor());
		if (!pObject || !pObject->FlatComponent->PhysicsProperties.bCanBeMagnetted || pObject->FlatComponent->Type != EFlatType::FT_Physic
			|| (pObject->FlatComponent->Mode != EFlatMode::FM_Free && pObject->FlatComponent->Mode != EFlatMode::FM_Suspend))
		{
			continue;
		}
		bool checkAttract = false;
		const FVector direction = (pObject->GetCenter() - pHuman->Camera->GetComponentLocation()).GetSafeNormal();
		if (RadToDeg(FMath::Acos(direction | pHuman->GetControlRotation().Vector())) > Angle * 0.5f)
		{
			// not in front: only when the player looks straight at it
			FHitResult hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			Params.AddIgnoredActor(pHuman);
			const FVector start = pHuman->Camera->GetComponentLocation();
			if (GetWorld()->LineTraceSingleByChannel(hit, start, start + pHuman->GetControlRotation().Vector() * Distance, ECC_PhysicsBody, Params))
			{
				checkAttract = hit.GetActor() == pObject;
			}
		}
		else
		{
			checkAttract = true;
		}
		bool already = false;
		for (int32 j = 0; j < attractions.Num() && !already; ++j)
		{
			already = attractions[j].pObject == pObject;
		}
		for (int32 j = 0; j < attacheds.Num() && !already; ++j)
		{
			already = attacheds[j].pObject == pObject;
		}
		if (!checkAttract || already)
		{
			continue;
		}
		FHitResult hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(pObject);
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(pHuman);
		if (GetWorld()->LineTraceSingleByChannel(hit, pObject->GetCenter(), pHuman->Camera->GetComponentLocation(), ECC_GameTraceChannel4, Params))
		{
			AFlatActor* pHitch = hit.GetActor() ? Cast<AFlatActor>(hit.GetActor()) : nullptr;
			if (!pHitch || pHitch->FlatComponent->Type != EFlatType::FT_Physic || (GetCenter() - pHitch->GetCenter()).Size() >= 80.0f)
			{
				continue;
			}
		}
		attractions.Add(FVictim(pObject));
		pObject->FlatComponent->SetMode(EFlatMode::FM_HoldNoCollision);
	}
}

void AMagnet::OnInteractChange(AActor* pInteractMaker)
{
	pHuman = Cast<AHuman>(pInteractMaker);
	if (!InteractiveComponent->bInteract)
	{
		while (attractions.Num() > 0)
		{
			attractions[0].pObject->FlatComponent->SetMode(EFlatMode::FM_Free);
			attractions.RemoveAt(0);
		}
		while (attacheds.Num() > 0)
		{
			attacheds[0].pObject->FlatComponent->SetMode(EFlatMode::FM_Free);
			attacheds.RemoveAt(0);
		}
	}
}
