// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Bullet.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABullet : public AFlatActor
{
	GENERATED_BODY()

public:
	ABullet();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bullet")
	UStaticMeshComponent* StaticMeshComponent;
};
