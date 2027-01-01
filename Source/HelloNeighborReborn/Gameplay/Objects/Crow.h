#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Crow.generated.h"

class AHuman;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACrow : public AFlatActor
{
	GENERATED_BODY()

public:
	ACrow();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound SeeSound;

	AHuman* m_pHuman;
	float m_fTimer;
};
