// ASimpleStatic: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "AI/Navigation/NavRelevantInterface.h"
#include "SimpleStatic.generated.h"

class UStaticMeshComponent;

// A static mesh the Neighbor's navigation treats as a long way round (UNavArea_Long over its bounds)
UCLASS()
class HELLONEIGHBORREBORN_API ASimpleStatic : public AFlatActor, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	ASimpleStatic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// INavRelevantInterface
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
	virtual bool IsNavigationRelevant() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0


};