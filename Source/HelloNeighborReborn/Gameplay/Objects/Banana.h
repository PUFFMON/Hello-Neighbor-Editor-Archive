// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Banana.generated.h"

class UInteractiveComponent;
class UStaticMesh;
class UStaticMeshComponent;

class AHuman;
class ASosed;

UCLASS()
class HELLONEIGHBORREBORN_API ABanana : public AFlatActor
{
	GENERATED_BODY()

public:
	ABanana();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Banana")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Banana")
	UStaticMesh* MeshFullBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Banana")
	UStaticMesh* MeshPellBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Banana")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Banana")
	float TimeSlipping;

	AHuman* Human;
	ASosed* Neighbour;

	/** 1 once it was eaten and only the peel is left. */
	int32 bPeel;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnInteract(AActor* User);
};
