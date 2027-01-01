// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "ApplyComponent.generated.h"

class AFlatActor;
class UPrimitiveComponent;

DECLARE_DELEGATE_RetVal_ThreeParams(bool, FOnApply, AActor*, AFlatActor*, UPrimitiveComponent*);

UCLASS()
class HELLONEIGHBORREBORN_API UApplyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UApplyComponent();

	/** Set by the item that owns this component. Returns true if the item was used up. */
	FOnApply OnApply;

	/** The player used the held item (left mouse button) on another item. */
	bool Execute(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
};
