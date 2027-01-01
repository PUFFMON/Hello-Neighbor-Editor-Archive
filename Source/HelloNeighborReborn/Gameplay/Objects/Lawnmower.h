// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Lawnmower.generated.h"

class AActor;
class UAudioComponent;
class UInteractiveComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALawnmower : public AFlatActor
{
	GENERATED_BODY()

public:
	ALawnmower();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* Wheel1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* Wheel2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* Wheel3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* Wheel4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UStaticMeshComponent* Knife;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	FSound LoopSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	FSound StartSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	FSound EndSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float timer;
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	void OnBeginInteract(AActor* pActionMaker);
	void OnEndInteract(AActor* pActionMaker);
};
