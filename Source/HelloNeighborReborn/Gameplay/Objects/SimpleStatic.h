// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "AI/Navigation/NavRelevantInterface.h"
#include "SimpleStatic.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASimpleStatic : public AFlatActor, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	ASimpleStatic();

	// INavRelevantInterface
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SimpleStatic")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SimpleStatic")
	TSubclassOf<class AFlatActor> Class;
};
