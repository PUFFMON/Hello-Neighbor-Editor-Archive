#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Radio.generated.h"

class UActionComponent;
class UAnimationAsset;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARadio : public AFlatActor
{
	GENERATED_BODY()

public:
	ARadio();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimOnOff;

	ERadioState m_eState;
	float m_fTimer;
	bool m_bBySosed;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnInteractChanged(AActor* pActor);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<ERadioState> GetRadioState() const { return m_eState; }

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeRadioState(ERadioState NewState);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetRadioState(ERadioState NewState);
};
