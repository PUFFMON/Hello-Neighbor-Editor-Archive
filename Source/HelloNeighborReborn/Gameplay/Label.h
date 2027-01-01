#pragma once

#include "HNTypes.h"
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

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetComponent* WidgetComponent;

private:
	UPROPERTY()
	UBillboardComponent* SpriteComponent;

public:
	AHuman* m_pHuman;
};
