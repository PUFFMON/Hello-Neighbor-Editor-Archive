#pragma once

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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void CheckDrawer();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound AttackSound;

	int32 m_nState;
	AStand* m_pStand;
	int32 m_nPart;
	AHuman* m_pHuman;
};
