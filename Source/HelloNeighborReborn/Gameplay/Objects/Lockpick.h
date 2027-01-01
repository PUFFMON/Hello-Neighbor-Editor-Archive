// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Lockpick.generated.h"

class AActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALockpick : public AFlatActor
{
	GENERATED_BODY()

public:
	ALockpick();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	FString Code;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	bool bOneOff;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
