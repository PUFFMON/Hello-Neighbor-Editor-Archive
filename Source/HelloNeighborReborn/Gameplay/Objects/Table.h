// ATable: size 0x690 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Stand.h"
#include "Table.generated.h"

class UHideHumanComponent;

// A table with drawers (AStand parts): the player can hide under it
UCLASS()
class HELLONEIGHBORREBORN_API ATable : public AStand
{
	GENERATED_BODY()

public:
	ATable();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHideHumanComponent* HideHumanComponent;   // 0x688

private:
	// Bound to ActionComponent: the table itself hides the player, the parts open and close
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
