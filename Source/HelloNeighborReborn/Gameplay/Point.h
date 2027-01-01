// APoint: size 0x398 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Point.generated.h"

class UBillboardComponent;

// A marked place on the level (Type: important, barricade, the Neighbor's start)
UCLASS()
class HELLONEIGHBORREBORN_API APoint : public AActor
{
	GENERATED_BODY()

public:
	APoint();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBillboardComponent* SpriteComponent;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EPointType Type;   // 0x390

};