#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RemoveTV.generated.h"

class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARemoveTV : public AFlatActor
{
	GENERATED_BODY()

public:
	ARemoveTV();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

private:
	void OnChangeInteract(AActor* pActor);
};
