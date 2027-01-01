// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Wall.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AWall : public AFlatActor
{
	GENERATED_BODY()

public:
	AWall();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wall")
	UStaticMeshComponent* StaticMeshComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void Eject(const FVector& direction);
	enum E_STATE
	{
		ES_NONE,
		ES_EJECTING,
		ES_FREE,
	};

private:
	E_STATE state;
	FVector ejectDir;
	float ejectDistance;
	float timeLeft;
};
