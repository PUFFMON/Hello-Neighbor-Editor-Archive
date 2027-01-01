#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bucket.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

ABucket::ABucket()
	: m_pDoor(nullptr)
	, m_fLastSpeed(0.0f)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	HelperComponent->OnTransformSave.AddUObject(this, &ABucket::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ABucket::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ABucket::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ABucket::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ABucket::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABucket::BeginPlay()
{
	Super::BeginPlay();
	trueDoor[0] = m_pDoor;
}

void ABucket::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float fSpeed = GetVelocity().Size();
	if (fSpeed <= 50.0f)
	{
		// it stopped: off the door
		if (m_pDoor && m_fLastSpeed > 50.0f)
		{
			m_pDoor->SetBucket(nullptr);
		}
	}
	else if (m_pDoor)
	{
		// moving: off the door when the player is in sight within 200
		AHuman* pHuman = AHuman::FindHuman();
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		const FVector vStart = GetActorLocation();
		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, pHuman->GetActorLocation(), ECC_Visibility, Params) &&
			Hit.GetActor() == pHuman && (vStart - Hit.ImpactPoint).Size() < 200.0f)
		{
			m_pDoor->SetBucket(nullptr);
		}
	}
	m_fLastSpeed = fSpeed;
}

// Into the inventory: off the door
void ABucket::GoToInventory(AHuman* pHuman)
{
	if (m_pDoor)
	{
		m_pDoor->SetBucket(nullptr);
	}
}

void ABucket::OnTransformCheck(int32 Index, bool* pResult)
{
	if (pResult)
	{
		*pResult = m_pDoor == trueDoor[Index];
	}
}

void ABucket::OnTransformSave(int32 Index)
{
	trueDoor[Index] = m_pDoor;
}

void ABucket::OnTransformSet(int32 Index, bool bInstant)
{
	m_pDoor = trueDoor[Index];
}

void ABucket::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		if (trueDoor[i])
		{
			Name = trueDoor[i]->GetName();
		}
		Ar << Name;
	}
}

void ABucket::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			trueDoor[i] = Cast<ADoor>(UFlatStatics::FindActor(Name));
			check(trueDoor[i] != NULL);
		}
		else
		{
			trueDoor[i] = nullptr;
		}
	}
}