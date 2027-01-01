#pragma once

#include "Gameplay/Objects/Stand.h"
#include "Table.generated.h"

class UHideHumanComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATable : public AStand
{
	GENERATED_BODY()

public:
	ATable();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHideHumanComponent* HideHumanComponent;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
