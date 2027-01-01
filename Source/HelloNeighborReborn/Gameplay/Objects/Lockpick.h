// ALockpick: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lockpick.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

// Opens a lock having its Code (used on it); bOneOff: used up then
UCLASS()
class HELLONEIGHBORREBORN_API ALockpick : public AFlatActor
{
	GENERATED_BODY()

public:
	ALockpick();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Code;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bOneOff;   // 0x4F0 mask 0xFF

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

};
