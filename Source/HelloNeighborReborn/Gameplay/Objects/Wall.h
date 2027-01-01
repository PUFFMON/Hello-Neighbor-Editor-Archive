#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Wall.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AWall : public AFlatActor
{
	GENERATED_BODY()

public:
	AWall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsTakeable() override;

	void Drill(const FVector& Direction);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	int32 m_nState;
	FVector m_vDirection;
	float m_fDistance;
	float m_fTimer;
};
