// ABoardMagnet: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "BoardMagnet.generated.h"

class AFlatActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A magnet for the school board: applied by the player where he looks on the board, it sticks there
UCLASS()
class HELLONEIGHBORREBORN_API ABoardMagnet : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoardMagnet();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Key;   // 0x4D8

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);

};
