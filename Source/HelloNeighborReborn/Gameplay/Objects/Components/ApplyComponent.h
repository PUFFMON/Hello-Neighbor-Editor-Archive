#pragma once

#include "HNTypes.h"
#include "ApplyComponent.generated.h"

class AFlatActor;

DECLARE_DELEGATE_RetVal_ThreeParams(bool, FOnApply, AActor*, AFlatActor*, UPrimitiveComponent*);

UCLASS()
class HELLONEIGHBORREBORN_API UApplyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UApplyComponent();

	bool MakeApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

	FOnApply OnApply;
};