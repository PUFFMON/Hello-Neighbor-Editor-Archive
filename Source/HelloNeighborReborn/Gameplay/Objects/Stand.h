// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Stand.generated.h"

class UActionComponent;
class UStaticMeshComponent;

/** Doors and drawers. */
enum EPartState
{
	PS_Closing,
	PS_Closed,
	PS_Opening,
	PS_Open,
};

USTRUCT(BlueprintType)
struct FStandPart
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StandPart")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StandPart")
	FRotator DeltaRotation;

	FStandPart()
	{
		DeltaLocation = FVector::ZeroVector;
		DeltaRotation = FRotator::ZeroRotator;
	}
};

/** Cabinets with up to four doors or drawers. */
UCLASS()
class HELLONEIGHBORREBORN_API AStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** How many doors or drawers have a mesh. */
	int32 NumParts() const;
	UStaticMeshComponent* GetPart(int32 Part) const;
	const FStandPart& GetPartData(int32 Part) const;

	void SetClosed(int32 Part);
	void SetOpened(int32 Part);
	bool AreAllClosed() const;

	/** Is this point in the middle of the cabinet? */
	bool IsInside(const FVector& Location) const;

	virtual void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	void SaveStandState(int32 Slot);
	void LoadStandState(int32 Slot, bool bReset);
	void CompareStandState(int32 Slot, bool& bSame);
	void SerializeStand(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part1StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part2StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part3StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part4StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part1Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part2Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part3Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part4Data;

	EPartState PartState[4];
	/** Where the parts are when closed. */
	FRotator PartStartRotation[4];
	FVector PartStartLocation[4];
	/** 0 = closed, 1 = open. */
	float PartBlend[4];
	/** The two remembered states, see UHelperComponent. */
	bool bSavedClosed[2][4];
};
