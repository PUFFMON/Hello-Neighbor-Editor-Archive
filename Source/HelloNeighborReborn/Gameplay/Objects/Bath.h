// ABath: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bath.generated.h"

class UActionComponent;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UHideHumanComponent;
class UStaticMeshComponent;

// A bath: the player hides in it, the Neighbor washes in it (the animations)
UCLASS()
class HELLONEIGHBORREBORN_API ABath : public AFlatActor
{
	GENERATED_BODY()

public:
	ABath();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UHideHumanComponent* HideHumanComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathWash;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathIn;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathOut;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathOpenTap;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBathCloseTap;   // 0x500

private:
	// The player hides in the bath
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);


public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);   // flags 0x08020800, parms 0x10
};
