#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bullet.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABullet : public AFlatActor
{
	GENERATED_BODY()

public:
	ABullet();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;
};
