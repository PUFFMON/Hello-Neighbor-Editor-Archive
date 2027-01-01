#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Phone.generated.h"

class AHandset;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API APhone : public AFlatActor
{
	GENERATED_BODY()

public:
	APhone();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector HandsetDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator HandsetDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APhone* RelationPhone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AHandset* Handset;
};