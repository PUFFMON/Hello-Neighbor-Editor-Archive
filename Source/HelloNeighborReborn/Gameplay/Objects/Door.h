// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Door.generated.h"

class ASosed;
class ANavLinkProxy;
class ADoorPart;
class AChair;
class UActionComponent;
class UStaticMeshComponent;

enum EDoorState
{
	DS_Closing,
	DS_Closed,
	DS_Opening,
	DS_Open,
};

USTRUCT(BlueprintType)
struct FDoorPartData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DoorPartData")
	FRotator DeltaRatation;

	FDoorPartData()
	{
		DeltaRatation = FRotator::ZeroRotator;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API ADoor : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginDestroy() override;

	/** 2 for a double door. */
	int32 NumParts() const;
	UStaticMeshComponent* GetPart(int32 Part) const;
	bool IsPartClosed(int32 Part) const;
	bool AreAllClosed() const;

	void Open(int32 Part);
	void Close(int32 Part);
	void CloseAll();
	void SetClosed(int32 Part);
	void SetOpened(int32 Part);

	/** Looks for locks and boards on the door. */
	void UpdateLocked();

	/** Makes or removes the ways through the door. */
	void UpdateNav();

	/** Hides the door, as if it was broken out. */
	void HideBroken();

	/** Breaks the door out of its frame. Returns the pieces. */
	TArray<ADoorPart*> Break();

	/** Is this point on the side where the door opens? */
	bool IsFront(const FVector& Location) const;

	FVector GetCenterPoint() const;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	void SaveDoorState(int32 Slot);
	void LoadDoorState(int32 Slot, bool bReset);
	void CompareDoorState(int32 Slot, bool& bSame);
	void SerializeDoor(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UStaticMeshComponent* Part1StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UStaticMeshComponent* Part2StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FDoorPartData Part1Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FDoorPartData Part2Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	bool bFrontal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FVector BucketDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FRotator BucketDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FVector DeltaCenterPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FRotator ChairDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FLocrot LockDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	bool bCanChairLock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FSound MoveSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FSound CreakOpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FSound CreakCloseSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FSound CantOpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FSound KnockSound;

	UPROPERTY()
	AChair* Chair;

	/** Ways through the door, one for each part. */
	TArray<ANavLinkProxy*> NavLinks;
	EDoorState PartState[2];
	/** Rotation of the parts when closed. */
	FRotator PartStartRotation[2];
	/** 0 = closed, 1 = open. */
	float PartBlend[2];
	/** Time after the start when the ways are put into the navigation again. */
	float NavTime;
	/** A lock or a board holds it shut. */
	bool bLocked;
	/** Only while the neighbour uses the door; then he does not react to its sounds. */
	bool bUsedBySosed;
	/** Broken out of its frame. */
	bool bBroken;
	/** The neighbour of this level. */
	ASosed* Sosed;
	bool bSosedHunting;
	/** The two remembered states, see UHelperComponent. */
	bool bSavedClosed[2][2];
	bool bSavedBroken[2];
};
