// ALabel: size 0x3A0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Label.generated.h"

class AHuman;
class UBillboardComponent;
class UWidgetComponent;

// A label in the world (a widget), shown while the label actor is not hidden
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
	UWidgetComponent* WidgetComponent;   // 0x388

private:
	UPROPERTY()
	UBillboardComponent* SpriteComponent;   // 0x390

public:
	AHuman* m_pHuman;   // 0x398

};
