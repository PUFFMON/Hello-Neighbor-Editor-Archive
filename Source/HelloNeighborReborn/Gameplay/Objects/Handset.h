#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Handset.generated.h"

class APhone;
class UApplyComponent;
class UAudioComponent;
class UInteractiveComponent;
class USoundCue;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AHandset : public AFlatActor
{
	GENERATED_BODY()

public:
	AHandset();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void AttachToPhone();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* CallSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* BusySound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound BellSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APhone* Phone;

	int32 m_nState;
	float m_fTimer;

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	void OnInteract(AActor* pActor);
	void OnInteractEnd(AActor* pActor);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
};
