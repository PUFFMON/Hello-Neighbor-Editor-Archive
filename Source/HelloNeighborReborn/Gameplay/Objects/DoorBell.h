// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "DoorBell.generated.h"

class AActor;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoorBell : public AElectric
{
	GENERATED_BODY()

public:
	ADoorBell();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorBel")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorBel")
	FSound Sound;


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
