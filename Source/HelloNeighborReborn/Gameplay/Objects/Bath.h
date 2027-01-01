#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bath.generated.h"

class UActionComponent;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UHideHumanComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABath : public AFlatActor
{
	GENERATED_BODY()

public:
	ABath();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UHideHumanComponent* HideHumanComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathWash;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathIn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathOut;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathOpenTap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathCloseTap;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);
};
