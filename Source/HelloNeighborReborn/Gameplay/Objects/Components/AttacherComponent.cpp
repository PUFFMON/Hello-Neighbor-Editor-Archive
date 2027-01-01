#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

UAttacherComponent::UAttacherComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
	if (GetOwner())
	{
		Cast<AFlatActor>(GetOwner())->FlatComponent->OnModeChanged.AddUObject(this, &UAttacherComponent::OnChangeMode);
		Cast<AFlatActor>(GetOwner())->OnFlatDestroyed.AddUObject(this, &UAttacherComponent::OnDestroyed);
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

void UAttacherComponent::AttachTo(AFlatActor* pParent)
{
	if (ParentFlat != pParent)
	{
		if (ParentFlat)
		{
			Cast<AFlatActor>(GetOwner())->GetPrimitiveComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			ParentFlat->AttacherComponent->ChildrenFlat.Remove(Cast<AFlatActor>(GetOwner()));
			ParentFlat = nullptr;
		}
		if (pParent)
		{
			ParentFlat = pParent;
			Cast<AFlatActor>(GetOwner())->GetPrimitiveComponent()->AttachToComponent(pParent->GetPrimitiveComponent(), FAttachmentTransformRules::KeepWorldTransform);
			ParentFlat->AttacherComponent->ChildrenFlat.AddUnique(Cast<AFlatActor>(GetOwner()));
		}
	}
}

void UAttacherComponent::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (ParentFlat && NewMode != EFlatMode::FM_Fixed)
	{
		AttachTo(nullptr);
	}
}

void UAttacherComponent::OnDestroyed()
{
	AttachTo(nullptr);
	for (int32 i = 0; i < ChildrenFlat.Num(); i++)
	{
		if (ChildrenFlat[i])
		{
			ChildrenFlat[i]->AttacherComponent->AttachTo(nullptr);
		}
	}
}
