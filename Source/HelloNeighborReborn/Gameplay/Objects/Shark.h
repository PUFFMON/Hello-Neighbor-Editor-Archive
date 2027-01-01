#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Shark.generated.h"

class AHuman;
class AWater;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AShark : public AFlatActor
{
	GENERATED_BODY()

public:
	AShark();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	AWater* m_pWater;
	AHuman* m_pHuman;
	FVector m_vTarget;
	float m_fTime;

private:
	AWater* FindWater();
	FVector GetRandomLocation();
};
