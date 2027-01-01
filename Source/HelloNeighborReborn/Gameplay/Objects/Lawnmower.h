// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lawnmower.generated.h"

class UActionComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALawnmower : public AFlatActor
{
	GENERATED_BODY()

public:
	ALawnmower();

	virtual void Tick(float DeltaSeconds) override;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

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
	UStaticMeshComponent* Knife;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lawnmower")
	UActionComponent* ActionComponent;
};
