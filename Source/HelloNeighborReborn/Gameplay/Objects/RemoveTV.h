// ARemoveTV: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RemoveTV.generated.h"

class UInteractiveComponent;
class UStaticMeshComponent;

// A TV remote: used (by the player or the Neighbor) it switches the TVs in sight within 30 degrees of the user's view
UCLASS()
class HELLONEIGHBORREBORN_API ARemoveTV : public AFlatActor
{
	GENERATED_BODY()

public:
	ARemoveTV();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4D0

private:
	void OnChangeInteract(AActor* pActor);

};
