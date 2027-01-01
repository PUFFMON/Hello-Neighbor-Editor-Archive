// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "RemoveTV.generated.h"

class AActor;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARemoveTV : public AFlatActor
{
	GENERATED_BODY()

public:
	ARemoveTV();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RemoveTV")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RemoveTV")
	UInteractiveComponent* InteractiveComponent;

	virtual void BeginPlay() override;

private:
	void OnChangeInteract(AActor* pInteractMaker);
};
