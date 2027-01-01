// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bucket.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Human/Human.h"

ABucket::ABucket()
{
	m_pDoor = nullptr;
	m_fVelocity = 0.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABucket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	const float fVelocity = GetVelocity().Size();
	if (fVelocity > 50.0f)
	{
		if (m_pDoor)
		{
			AHuman* pHuman = AHuman::FindHuman();
			FCollisionQueryParams CollisionParms;
			CollisionParms.AddIgnoredActor(this);
			FHitResult hit;
			const FVector vPos = GetActorLocation();
			if (GetWorld()->LineTraceSingleByChannel(hit, vPos, pHuman->GetActorLocation(), ECC_Visibility, CollisionParms)
				&& hit.GetActor() == pHuman && (hit.ImpactPoint - vPos).Size() < 200.0f)
			{
				m_pDoor->SetBucket(nullptr);
			}
		}
	}
	else if (m_pDoor && m_fVelocity > 50.0f && fVelocity <= 50.0f)
	{
		m_pDoor->SetBucket(nullptr);
	}
	m_fVelocity = fVelocity;
}

bool ABucket::IsNeedSave() const
{
	return m_pDoor == nullptr;
}

void ABucket::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ABucket::Load() pJsonObject == nullptr"));
		return;
	}
	Super::Load(pJsonObject);
}

void ABucket::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ABucket::Save() pJsonObject == nullptr"));
		return;
	}
	Super::Save(pJsonObject);
}

void ABucket::Grab(AActor* pGrabObject)
{
	Super::Grab(pGrabObject);
	if (m_pDoor)
	{
		m_pDoor->SetBucket(nullptr);
	}
}

void ABucket::SetDoor(ADoor* pDoor)
{
	m_pDoor = pDoor;
}

#if WITH_EDITOR
void ABucket::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("m_pDoor"))
	{
		SetDoor(nullptr);
	}
	Super::PreEditChange(e);
}

void ABucket::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("m_pDoor"))
	{
		SetDoor(m_pDoor);
	}
	Super::PostEditChangeProperty(e);
}
#endif
