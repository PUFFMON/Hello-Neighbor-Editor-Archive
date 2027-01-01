// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Spider.generated.h"

class AHuman;
class AStand;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASpider : public AFlatActor
{
	GENERATED_BODY()

public:
	ASpider();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spider")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spider")
	FSound AttackSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void Charge();
	enum E_STATE
	{
		ES_AUTO,
		ES_NONE,
		ES_CHARGED,
		ES_ATTACK,
	};

private:
	E_STATE state;
	AStand* pStand;
	int32 partIndex;
	AHuman* pHuman;
};
