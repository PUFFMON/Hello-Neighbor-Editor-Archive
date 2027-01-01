// UActionComponent: size 0x110 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "ActionComponent.generated.h"

// Someone (the player, the Neighbor) uses a part of the object (who, which component)
DECLARE_DELEGATE_TwoParams(FOnAction, AActor*, UPrimitiveComponent*);

// Makes an object usable: the owner binds its reaction to OnAction
UCLASS()
class HELLONEIGHBORREBORN_API UActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UActionComponent();

	// Uses the object (OnAction)
	void MakeAction(AActor* pActor, UPrimitiveComponent* pComponent);

	FOnAction OnAction;   // 0xD0
};
