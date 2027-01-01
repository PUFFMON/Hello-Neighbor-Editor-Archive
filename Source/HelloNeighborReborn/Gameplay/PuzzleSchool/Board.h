#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Board.generated.h"

class ADoor;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;

	ADoor* trueDoor[2];

private:
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
