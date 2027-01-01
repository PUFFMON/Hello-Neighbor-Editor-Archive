// UAttacherComponent: size 0xF0 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "AttacherComponent.generated.h"

class AFlatActor;

// Attaches an object to another one (the children follow their parent)
UCLASS()
class HELLONEIGHBORREBORN_API UAttacherComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAttacherComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Attaches the owner to a parent object (nullptr: detaches it)
	void AttachTo(AFlatActor* pParent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* ParentFlat;   // 0xD0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> ChildrenFlat;   // 0xD8

	// 0xE8 - 0xF0: 8 bytes no code of the original reads or writes
	uint8 Pad_E8[0x8];

private:
	// Bound to the owner's FlatComponent: any mode but FM_Fixed detaches the owner
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Bound to the owner: detaches the owner and its children
	void OnDestroyed();
};
