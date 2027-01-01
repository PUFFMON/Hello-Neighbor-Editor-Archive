// APerforator: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Perforator.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

// A perforator: applied to a piece of wall held in place it drills it out, away from the user
UCLASS()
class HELLONEIGHBORREBORN_API APerforator : public AFlatActor
{
	GENERATED_BODY()

public:
	APerforator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);

};
