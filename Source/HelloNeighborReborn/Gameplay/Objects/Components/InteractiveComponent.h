#pragma once

#include "HNTypes.h"
#include "InteractiveComponent.generated.h"

DECLARE_DELEGATE_OneParam(FInteractEvent, AActor*);

UCLASS()
class HELLONEIGHBORREBORN_API UInteractiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractiveComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetIsInteract(AActor* pActor, bool bNewInteract);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EInteractiveType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bInteract;

	FInteractEvent OnInteract;
	FInteractEvent OnInteractEnd;
	bool m_bSavedInteract[2];

private:
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};