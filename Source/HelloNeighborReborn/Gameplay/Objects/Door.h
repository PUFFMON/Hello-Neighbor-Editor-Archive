#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Door.generated.h"

class ABucket;
class AChair;
class ALock;
class ANavLinkProxy;
class ASosed;
class UActionComponent;
class UAnimationAsset;
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct FDoorPartData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRatation;
};

UCLASS()
class HELLONEIGHBORREBORN_API ADoor : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	void UpdateNavLinks();

	int32 GetPartCount() const;
	UStaticMeshComponent* GetPart(int32 Index) const { return Index == 0 ? Part1StaticMeshComponent : Part2StaticMeshComponent; }
	const FDoorPartData& GetPartData(int32 Index) const { return Index == 0 ? Part1Data : Part2Data; }
	void OpenPart(int32 Index);
	void ClosePart(int32 Index);
	void SetOpen(int32 Set, bool bInstant);
	void OpenAll();

	AChair* FindBlockChair() const;
	ALock* FindLock() const;
	ABucket* FindBucket() const;
	AActor* FindBoard() const;
	bool IsBlocked() const { return FindBoard() || FindLock(); }
	bool CanNeighborUse() const { return !bExit && !IsBlocked(); }

	EDoorState GetDoorState() const;
	void SetDoorState(EDoorState State, ACharacter* Pawn, float Force);
	bool IsLock() const { return FindLock() != nullptr; }
	bool IsPartShut(int32 Index) const { return Index >= 0 && Index < 2 && m_PartState[Index] < 2; }
	bool IsAnyPartOpen() const { return m_PartState[0] >= 2 || (GetPartCount() > 1 && m_PartState[1] >= 2); }
	void SetLock(bool) {}
	AChair* GetBlockChair() const { return FindBlockChair(); }
	void SetBlockChair(AChair* pChair);
	void SetBucket(ABucket* pBucket) { UpdateNavLinks(); }
	ABucket* TrySetBucket() { return FindBucket(); }
	const FVector& GetDirectionOpen() const { return DirectionOpen; }
	float GetDefaultForce() const { return 0.0f; }
	USceneComponent* GetKeyHole() const { return RootComponent; }
	FVector GetLeftPoint() const { return GetPassagePoint(1.0f); }
	FVector GetRightPoint() const { return GetPassagePoint(-1.0f); }
	void SetBlockTime(float fTime) { m_fBlockTime = fTime; }
	float m_fBlockTime = 0.0f;
	FVector GetFrontVector();
	bool CheckFront(const FVector& Location);
	int32 GetCountPass() const { return m_nCountPass; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced)
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced)
	UStaticMeshComponent* Part1StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced)
	UStaticMeshComponent* Part2StaticMeshComponent;

	UPROPERTY(EditAnywhere)
	FDoorPartData Part1Data;

	UPROPERTY(EditAnywhere)
	FDoorPartData Part2Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bFrontal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bExit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BucketDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator BucketDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaCenterPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator ChairDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanChairLock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CloseSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CantOpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound KnockSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bKeyHole;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DirectionOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimFrontOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimFrontClose;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBackOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimBackClose;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimKnockDoor;

protected:
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void FinishClose(int32 Index);
	void FinishOpen(int32 Index);
	FVector GetPassagePoint(float Side) const;
	void DestroyNavLinks();
	void DisableDuplicateCinematicCollision();
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant) { SetOpen(Index, bInstant); }
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

	TArray<ANavLinkProxy*> m_NavLinks;
	int32 m_PartState[2];
	FRotator m_PartBase[2];
	float m_PartAlpha[2];
	ASosed* m_pSosed;
	bool m_bBySosed;
	bool m_bUnreachable;
	bool m_bPathChecked;
	float m_fCheckTime;
	bool m_bSavedClosed[2][2];
	int32 m_nCountPass;
	FVector m_PartCenter[2];
	float m_fNavDelay;
	float m_fNavRefresh = 0.0f;
};
