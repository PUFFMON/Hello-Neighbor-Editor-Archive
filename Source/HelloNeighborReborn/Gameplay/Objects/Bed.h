// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Bed.generated.h"

class AActor;
class UAnimationAsset;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABed : public AFlatActor
{
	GENERATED_BODY()

public:
	ABed();
	virtual bool IsSave() const { return false; }
	FVector GetCharacterPointPos() const { return CharacterPoint->GetComponentLocation(); }
	float GetSpeedCharacterMove() const { return m_fSpeedCharacterMove; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed", meta = (DisplayName = "CharacterPoint"))
	USceneComponent* CharacterPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed", meta = (DisplayName = "SpeedCharacterMove"))
	float m_fSpeedCharacterMove;

	bool m_bUnderBed;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimSitDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimStandUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimSleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimLayDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimWeakUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimUnderBed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimFoundUnderBed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed|Animation")
	UAnimationAsset* AnimNotFoundUnderBed;


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
