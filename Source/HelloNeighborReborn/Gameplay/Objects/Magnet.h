// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Magnet.generated.h"

class AActor;
class AFlatActor;
class AHuman;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AMagnet : public AElectric
{
	GENERATED_BODY()

public:
	AMagnet();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	void OnInteractChange(AActor* pInteractMaker);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnet")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnet")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnet")
	float Distance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnet")
	float Angle;

	struct FVictim
	{
		AFlatActor* pObject;
		float speed;
		FVictim(AFlatActor* Param0)
		{
			pObject = Param0;
			speed = 0.0f;
		}
		FVictim()
		{
			pObject = nullptr;
			speed = 0.0f;
		}
	};

private:
	TArray<FVictim> attractions;
	TArray<FVictim> attacheds;
	AHuman* pHuman;
};
