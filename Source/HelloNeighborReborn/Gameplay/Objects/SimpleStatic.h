// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "SimpleStatic.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASimpleStatic : public AFlatActor, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	ASimpleStatic();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SimpleStatic")
	UStaticMeshComponent* StaticMeshComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
};
