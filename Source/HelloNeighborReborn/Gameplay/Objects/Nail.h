// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Nail.generated.h"

class ABoard;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ANail : public AFlatActor
{
	GENERATED_BODY()

public:
	ANail();
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	void SetBoard(ABoard* pBoard);
	void Eject();
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	ABoard* Board;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	FSound EjectNailSound;
};
