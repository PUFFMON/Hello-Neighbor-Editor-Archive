// ABed: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bed.generated.h"

class UActionComponent;
class UAnimationAsset;
class AHuman;
class UHideHumanComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A bed: the player hides under it (standing low enough); the player's bed restores the level
UCLASS()
class HELLONEIGHBORREBORN_API ABed : public AFlatActor
{
	GENERATED_BODY()

public:
	ABed();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// The player stands low enough to get under the bed
	bool CheckHuman(AHuman* pHuman);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHideHumanComponent* HideHumanComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPlayerBed;   // 0x4E0 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSitDown;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStandUp;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSleep;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimLayDown;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWeakUp;   // 0x508

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
