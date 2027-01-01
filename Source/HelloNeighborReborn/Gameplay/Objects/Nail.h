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
	virtual void Tick(float DeltaSeconds) override;

	void Empty();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABoard* Board;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound EjectNailSound;

	ABoard* trueBoard[2];

private:
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
