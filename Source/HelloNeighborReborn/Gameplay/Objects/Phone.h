// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Phone.generated.h"

class AHandset;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API APhone : public AFlatActor
{
	GENERATED_BODY()

public:
	APhone();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	FVector HandsetDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	FRotator HandsetDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	APhone* RelationPhone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Phone")
	AHandset* Handset;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif
};
