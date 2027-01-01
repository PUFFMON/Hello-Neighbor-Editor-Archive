// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Board.generated.h"

class ADoor;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoard();
	virtual void BeginPlay() override;
	void SetDoor(ADoor* pDoor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	ADoor* Door;


protected:
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	ADoor* m_pDoor;
};
