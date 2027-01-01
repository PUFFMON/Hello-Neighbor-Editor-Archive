// ABoard: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Board.generated.h"

class ADoor;
class UStaticMeshComponent;

// A board nailed over a door (fixed with it until its last nail is pulled out)
UCLASS()
class HELLONEIGHBORREBORN_API ABoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;   // 0x4D0

	// Door per placement slot
	ADoor* trueDoor[2];   // 0x4D8

private:
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};
