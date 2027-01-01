// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stand.h"
#include "Table.generated.h"

class AActor;
class UHideHumanComponent;
class UPrimitiveComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATable : public AStand
{
	GENERATED_BODY()

public:
	ATable();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Table")
	UHideHumanComponent* HideHumanComponent;


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
