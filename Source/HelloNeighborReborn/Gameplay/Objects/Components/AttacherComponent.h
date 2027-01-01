#pragma once

#include "HNTypes.h"
#include "AttacherComponent.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UAttacherComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAttacherComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void AttachTo(AFlatActor* pParent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* ParentFlat;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> ChildrenFlat;

	uint8 Pad_E8[0x8];

private:
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnDestroyed();
};
