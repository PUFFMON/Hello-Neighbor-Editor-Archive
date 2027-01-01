// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Radio.generated.h"

class UActionComponent;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARadio : public AFlatActor
{
	GENERATED_BODY()

public:
	ARadio();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);
	void OnInteract(AActor* User);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UInteractiveComponent* InteractiveComponent;

	/** Time since the neighbour last heard it. */
	float SoundTime;
	/** The neighbour switched it; then he does not react to it. */
	int32 bBySosed;
};
