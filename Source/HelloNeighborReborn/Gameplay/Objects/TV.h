// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Device.h"
#include "TV.generated.h"

class UActionComponent;
class UAudioComponent;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATV : public ADevice
{
	GENERATED_BODY()

public:
	ATV();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);
	void OnSetOn();
	void OnSetOff();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	UMaterialInterface* MaterialOn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	FSound Sound;

	UPROPERTY()
	UMaterialInterface* MaterialOff;

	/** Time until the neighbour hears it again. */
	float SoundTime;
	/** The neighbour switched it; then he does not react to it. */
	int32 bBySosed;
};
