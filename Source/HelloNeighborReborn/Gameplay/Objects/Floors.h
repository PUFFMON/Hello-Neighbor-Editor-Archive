// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Floors.generated.h"

class AElevator;
class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFloors : public AFlatActor
{
	GENERATED_BODY()

public:
	AFloors();

	virtual void BeginPlay() override;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UStaticMeshComponent* Button1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UStaticMeshComponent* Button2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UStaticMeshComponent* Button3Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UStaticMeshComponent* Button4Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floors")
	AElevator* Elevator;
};
