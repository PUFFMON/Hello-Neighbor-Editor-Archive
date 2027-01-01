#pragma once

#include "HNTypes.h"
#include "ActionComponent.generated.h"

DECLARE_DELEGATE_TwoParams(FOnAction, AActor*, UPrimitiveComponent*);

UCLASS()
class HELLONEIGHBORREBORN_API UActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UActionComponent();

	void MakeAction(AActor* pActor, UPrimitiveComponent* pComponent);

	FOnAction OnAction;
};
