// ANail: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Nail.generated.h"

class ABoard;
class UStaticMeshComponent;

// A nail holding a board (fixed with it); pulled out (a nailpuller) it falls, and the board with the last of its nails
UCLASS()
class HELLONEIGHBORREBORN_API ANail : public AFlatActor
{
	GENERATED_BODY()

public:
	ANail();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Pulls the nail out of its board
	void Empty();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABoard* Board;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound EjectNailSound;   // 0x4D8

	// Board per placement slot
	ABoard* trueBoard[2];   // 0x4E8

private:
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};
