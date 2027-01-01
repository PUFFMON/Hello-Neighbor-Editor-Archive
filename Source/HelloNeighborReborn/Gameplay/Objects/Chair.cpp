// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Chair.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AChair::AChair()
{
	m_pBlockDoor = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &AChair::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AChair::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Load(pJsonObject);
	FString srBlockDoor;
	if (pJsonObject->TryGetStringField(TEXT("BlockDoor"), srBlockDoor))
	{
		if (srBlockDoor.IsEmpty())
		{
			if (m_pBlockDoor)
			{
				m_pBlockDoor->BlockChair(nullptr);
				SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 3.0f));
			}
		}
		else
		{
			ADoor* pDoor = FindActorByName<ADoor>(srBlockDoor);
			if (pDoor)
			{
				if (m_pBlockDoor)
				{
					m_pBlockDoor->BlockChair(nullptr);
				}
				pDoor->BlockChair(this);
			}
		}
	}
}

void AChair::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Save(pJsonObject);
	FString srBlockDoor;
	if (m_pBlockDoor)
	{
		srBlockDoor = m_pBlockDoor->GetName();
	}
	pJsonObject->SetStringField(TEXT("BlockDoor"), srBlockDoor);
}

void AChair::Grab(AActor* pGrabObject)
{
	if (m_pBlockDoor)
	{
		m_pBlockDoor->BlockChair(nullptr);
	}
}

void AChair::SetDoor(ADoor* pDoor)
{
	if (pDoor)
	{
		if (!m_pBlockDoor)
		{
			// the chair stands on the side the door opens to
			if (pDoor->GetDirectionOpen().Y > 0.0f)
			{
				SetActorTransform(m_TransformAboutDoor * pDoor->GetActorTransform());
			}
			else
			{
				SetActorTransform(m_TransformAboutDoor * FTransform(FRotator(0.0f, 180.0f, 0.0f)) * pDoor->GetActorTransform());
			}
			FlatComponent->SetMode(EFlatMode::FM_Fixed);
		}
	}
	else if (m_pBlockDoor)
	{
		if (FlatComponent->Mode < EFlatMode::FM_HumanHand || FlatComponent->Mode > EFlatMode::FM_Inventory)
		{
			FlatComponent->SetMode(EFlatMode::FM_Free);
		}
	}
	m_pBlockDoor = pDoor;
}

bool AChair::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	ADoor* pDoor = Cast<ADoor>(pTarget);
	if (pDoor && pDoor->IsClose() && pDoor->IsOpeningSide(pApplyMaker->GetActorLocation()))
	{
		pDoor->BlockChair(this);
		return true;
	}
	return false;
}

#if WITH_EDITOR
void AChair::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("m_pBlockDoor"))
	{
		SetDoor(nullptr);
	}
	Super::PreEditChange(e);
}

void AChair::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("m_pBlockDoor"))
	{
		ADoor* pDoor = m_pBlockDoor;
		m_pBlockDoor = nullptr;
		SetDoor(pDoor);
	}
	Super::PostEditChangeProperty(e);
}
#endif
