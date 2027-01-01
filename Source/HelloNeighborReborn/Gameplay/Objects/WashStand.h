// AWashStand: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "WashStand.generated.h"

class AActor;
class UActionComponent;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A wash stand: the Neighbor washes his hands at it (the blueprint plays the animations)
UCLASS()
class HELLONEIGHBORREBORN_API AWashStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AWashStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashStart;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashLoop;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashEnd;   // 0x4E8

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent);   // flags 0x08020800, parms 0x10

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);   // flags 0x08020800, parms 0x10
};
