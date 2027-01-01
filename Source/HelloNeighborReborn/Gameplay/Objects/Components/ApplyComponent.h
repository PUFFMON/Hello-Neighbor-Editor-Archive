// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "ApplyComponent.generated.h"

class AActor;
class AFlatActor;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UApplyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UApplyComponent();

	DECLARE_DELEGATE_RetVal_ThreeParams(bool, FApplyEvent, AActor*, AFlatActor*, UPrimitiveComponent*);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FApplyDelegate, AActor*, ApplyActor, AFlatActor*, TraceActor, UPrimitiveComponent*, TraceComponent);
	bool MakeApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	FApplyEvent OnApplyDelegate;

protected:
	UPROPERTY(BlueprintAssignable)
	FApplyDelegate OnApply;

	UPROPERTY(BlueprintReadWrite, Category = "ApplyComponent", meta = (DisplayName = "ApplyResult"))
	bool m_bApplyResult;
};
