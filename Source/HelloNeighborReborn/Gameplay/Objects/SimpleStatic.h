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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
	virtual bool IsNavigationRelevant() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;
};