// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Nail.generated.h"

class ABoard;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ANail : public AFlatActor
{
	GENERATED_BODY()

public:
	ANail();

	virtual void BeginPlay() override;

	/** Puts the nail into a board, or lets it fall with nullptr. */
	void SetBoard(ABoard* NewBoard);

	/** With the last nail the board falls off. */
	void PullOut();

	void SaveNailState(int32 StateSlot);
	void LoadNailState(int32 StateSlot, bool bReset);
	void CompareNailState(int32 StateSlot, bool& bSame);
	void SaveNailGame(FArchive& Ar);
	void LoadNailGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	ABoard* Board;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nail")
	int32 Slot;

	/** The two remembered states, see UHelperComponent. */
	ABoard* SavedBoard[2];
};
