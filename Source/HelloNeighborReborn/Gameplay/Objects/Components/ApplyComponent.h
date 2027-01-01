// UApplyComponent: size 0x110 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "ApplyComponent.generated.h"

class AFlatActor;

// Someone (the player) uses the object on another one (which component of it was aimed at); true when it worked
DECLARE_DELEGATE_RetVal_ThreeParams(bool, FOnApply, AActor*, AFlatActor*, UPrimitiveComponent*);

// Makes an object usable on other objects: the owner binds its reaction to OnApply
UCLASS()
class HELLONEIGHBORREBORN_API UApplyComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UApplyComponent();

	// OnApply; false when nothing is bound
	bool MakeApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

	FOnApply OnApply;   // 0xD0
};