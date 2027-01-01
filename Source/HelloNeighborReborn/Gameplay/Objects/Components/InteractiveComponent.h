// UInteractiveComponent: size 0x170 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "InteractiveComponent.generated.h"

// The interaction with an object began or ended (who)
DECLARE_DELEGATE_OneParam(FInteractEvent, AActor*);

// Makes an object usable (switched on and off) while held, or independently of holding (Type); the owner reacts to
// the interaction beginning and ending; it ends when the object leaves the hands
UCLASS()
class HELLONEIGHBORREBORN_API UInteractiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractiveComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Begins (only while the owner is held as Type allows) or ends the interaction
	void SetIsInteract(AActor* pActor, bool bNewInteract);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EInteractiveType Type;   // 0xD0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bInteract;   // 0xD1 mask 0xFF

	FInteractEvent OnInteract;   // 0xE0
	FInteractEvent OnInteractEnd;   // 0x120
	// bInteract per placement slot
	bool m_bSavedInteract[2];   // 0x160

private:
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Placement slots and saved games, bound to the owner's helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};