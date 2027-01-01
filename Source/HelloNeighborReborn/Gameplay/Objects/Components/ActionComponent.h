// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "ActionComponent.generated.h"

class UPrimitiveComponent;

DECLARE_DELEGATE_TwoParams(FOnAction, AActor*, UPrimitiveComponent*);

UCLASS()
class HELLONEIGHBORREBORN_API UActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UActionComponent();

	/** Set by the item that owns this component. */
	FOnAction OnAction;

	/** The player pressed the action key (E) on the item, or the neighbour uses it. */
	void Execute(AActor* User, UPrimitiveComponent* HitComponent);
};
