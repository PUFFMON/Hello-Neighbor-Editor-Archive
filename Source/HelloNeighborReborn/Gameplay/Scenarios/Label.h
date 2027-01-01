// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Label.generated.h"

class AHuman;
class UBillboardComponent;
class UWidgetComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALabel : public AActor
{
	GENERATED_BODY()

public:
	ALabel();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Label")
	UWidgetComponent* WidgetComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY()
	UBillboardComponent* SpriteComponent;

	AHuman* pHuman;
};
