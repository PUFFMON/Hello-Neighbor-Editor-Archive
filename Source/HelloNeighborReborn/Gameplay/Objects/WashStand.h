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

UCLASS()
class HELLONEIGHBORREBORN_API AWashStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AWashStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWashEnd;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);
};
