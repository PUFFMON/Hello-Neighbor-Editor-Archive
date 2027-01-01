// ARadio: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Radio.generated.h"

class UActionComponent;
class UAnimationAsset;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

// A radio: switched on (used, or interacted with) it plays its sound, which the Neighbor hears once a second unless he
// switched it on himself
UCLASS()
class HELLONEIGHBORREBORN_API ARadio : public AFlatActor
{
	GENERATED_BODY()

public:
	ARadio();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimOnOff;   // 0x4F8

	ERadioState m_eState;   // 0x500
	// Time since the Neighbor last heard the radio
	float m_fTimer;   // 0x504
	// The Neighbor switched it
	bool m_bBySosed;   // 0x508

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnInteractChanged(AActor* pActor);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<ERadioState> GetRadioState() const { return m_eState; }   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeRadioState(ERadioState NewState);   // flags 0x08020800, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetRadioState(ERadioState NewState);   // flags 0x04020401, parms 0x1
};
