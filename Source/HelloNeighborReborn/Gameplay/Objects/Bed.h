#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bed.generated.h"

class UActionComponent;
class UAnimationAsset;
class AHuman;
class UHideHumanComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABed : public AFlatActor
{
	GENERATED_BODY()

public:
	ABed();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool CheckHuman(AHuman* pHuman);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHideHumanComponent* HideHumanComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPlayerBed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSitDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStandUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimLayDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWeakUp;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
