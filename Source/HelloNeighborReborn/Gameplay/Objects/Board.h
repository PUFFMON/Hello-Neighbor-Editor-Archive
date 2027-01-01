// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Board.generated.h"

class AExit;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoard();

	virtual void BeginPlay() override;

	/** Nails the board to a door, or lets it fall with nullptr. */
	void SetExit(AExit* NewExit);

	void SaveBoardState(int32 StateSlot);
	void LoadBoardState(int32 StateSlot, bool bReset);
	void CompareBoardState(int32 StateSlot, bool& bSame);
	void SaveBoardGame(FArchive& Ar);
	void LoadBoardGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	AExit* Exit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	int32 Slot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	FLocrot Nail1Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	FLocrot Nail2Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	FLocrot Nail3Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Board")
	FLocrot Nail4Delta;

	/** The two remembered states, see UHelperComponent. */
	AExit* SavedExit[2];
};
