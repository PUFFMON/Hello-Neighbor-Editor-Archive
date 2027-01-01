// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Socket.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASocket : public AElectric
{
	GENERATED_BODY()

public:
	ASocket();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Socket")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Socket")
	FVector ForkDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Socket")
	FRotator ForkDeltaRotation;
};
