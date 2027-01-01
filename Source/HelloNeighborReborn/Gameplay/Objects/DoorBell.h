// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Electric.h"
#include "DoorBell.generated.h"

class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoorBell : public AElectric
{
	GENERATED_BODY()

public:
	ADoorBell();

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorBell")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorBell")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorBell")
	FSound Sound;
};
