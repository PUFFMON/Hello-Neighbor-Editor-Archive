#pragma once

#include "HNTypes.h"
#include "Point.generated.h"

class UBillboardComponent;

UCLASS()
class HELLONEIGHBORREBORN_API APoint : public AActor
{
	GENERATED_BODY()

public:
	APoint();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EPointType Type;
};