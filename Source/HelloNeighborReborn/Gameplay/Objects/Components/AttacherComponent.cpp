// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

UAttacherComponent::UAttacherComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	ParentFlat = nullptr;
	pConstraint = nullptr;
	if (AFlatActor* pActor = Cast<AFlatActor>(GetOwner()))
	{
		pActor->FlatComponent->OnChangeModeDelegate.AddUObject(this, &UAttacherComponent::OnChangeMode);
		pActor->OnDestroy.AddUObject(this, &UAttacherComponent::OnDestroy);
	}
}

void UAttacherComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UAttacherComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

AFlatActor* UAttacherComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UAttacherComponent::AttachTo(AFlatActor* pObject)
{
	if (ParentFlat == pObject)
	{
		return;
	}
	Detach();
	if (pObject)
	{
		ParentFlat = pObject;
		GetFlatActor()->GetPrimitiveComponent()->AttachToComponent(pObject->GetPrimitiveComponent(), FAttachmentTransformRules::KeepWorldTransform);
		ParentFlat->AttacherComponent->ChildrenFlat.AddUnique(GetFlatActor());
	}
}

void UAttacherComponent::Detach()
{
	if (ParentFlat)
	{
		GetFlatActor()->GetPrimitiveComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		ParentFlat->AttacherComponent->ChildrenFlat.Remove(GetFlatActor());
		ParentFlat = nullptr;
	}
}

bool UAttacherComponent::IsAttaching()
{
	return ParentFlat != nullptr;
}

void UAttacherComponent::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (ParentFlat && newMode != EFlatMode::FM_Fixed)
	{
		AttachTo(nullptr);
	}
}

void UAttacherComponent::OnDestroy()
{
	Detach();
	const TArray<AFlatActor*> Children = ChildrenFlat;
	for (AFlatActor* pChild : Children)
	{
		if (pChild)
		{
			pChild->AttacherComponent->Detach();
		}
	}
}

#if WITH_EDITOR
void UAttacherComponent::PreEditChange(UProperty* e)
{
	if (e)
	{
		if (e->GetFName() == TEXT("ParentFlat"))
		{
			AttachTo(nullptr);
		}
		else if (e->GetFName() == TEXT("ChildrenFlat"))
		{
			const TArray<AFlatActor*> Children = ChildrenFlat;
			for (AFlatActor* pChild : Children)
			{
				if (pChild)
				{
					pChild->AttacherComponent->Detach();
				}
			}
		}
	}
	Super::PreEditChange(e);
}

void UAttacherComponent::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property)
	{
		if (e.Property->GetFName() == TEXT("ParentFlat"))
		{
			AFlatActor* pTemp = ParentFlat;
			ParentFlat = nullptr;
			if (pTemp)
			{
				AttachTo(pTemp);
			}
		}
		else if (e.Property->GetFName() == TEXT("ChildrenFlat"))
		{
			const TArray<AFlatActor*> Children = ChildrenFlat;
			for (AFlatActor* pChild : Children)
			{
				if (pChild)
				{
					pChild->AttacherComponent->AttachTo(GetFlatActor());
				}
			}
		}
	}
	Super::PostEditChangeProperty(e);
}
#endif
