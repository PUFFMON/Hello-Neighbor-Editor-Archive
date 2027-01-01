// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Door.generated.h"

class AActor;
class ABucket;
class AChair;
class ACharacter;
class ANavLinkProxy;
class UAnimationAsset;
class UBoxComponent;
class UPrimitiveComponent;
class UProperty;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoor : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoor();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;

	UFUNCTION(BlueprintPure, Category = "Door", meta = (DisplayName = "GetDoorState"))
	EDoorState GetDoorState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Door", meta = (DisplayName = "SetDoorState"))
	void SetDoorState(EDoorState State, ACharacter* Pawn, float Force = 0.0f);

	UFUNCTION(BlueprintCallable, Category = "Door", meta = (DisplayName = "SetForceDoorState"))
	void SetForceDoorState(EDoorState State, ACharacter* Pawn);

	UFUNCTION(BlueprintPure, Category = "Door", meta = (DisplayName = "IsBlockChair"))
	bool IsBlockChair() const { return (m_pBlockChair != nullptr); }

	UFUNCTION(BlueprintPure, Category = "Door", meta = (DisplayName = "IsLock"))
	bool IsLock() const { return m_bLock; }

	const FVector& GetDirectionOpen() const { return m_vDirectionOpen; }
	FVector GetWorldDirectionOpen() const;
	uint32 GetCountPass() const { return m_nCountPass; }
	bool IsOpen() const { return (m_eState == EDoorState::DS_OPEN); }
	bool IsClose() const { return (m_eState == EDoorState::DS_CLOSE); }
	bool IsOpeningSide(const FVector& vPos) const;
	FVector GetPosLeftPointLink() const { return LeftPointLinkProxy->GetComponentLocation(); }
	FVector GetPosRightPointLink() const { return RightPointLinkProxy->GetComponentLocation(); }
	FVector GetPosKeyHole() const { return KeyHole->GetComponentLocation(); }
	FVector GetPosTrapPoint() const { return TrapPoint->GetComponentLocation(); }
	float GetDefaultForce() const { return m_fDefaultForce; }

	UFUNCTION(BlueprintPure, Category = "Door", meta = (DisplayName = "GetCurrentForce"))
	float GetCurrentForce() const { return m_fCurrentForce; }

	void BlockChair(AChair* pChair);
	AChair* GetBlockChair() const { return m_pBlockChair; }
	ABucket* GetBucket() const { return m_pBucket; }
	ABucket* SetBucketOnDoor();
	void SetBucket(ABucket* pBucket);
	bool IsBlockByTime() const { return (0.0f < m_fTimeBlock); }
	void SetTimeBlock(float fTime);
	void SetCheckHit(bool bCheckHit);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeDoorState"))
	void OnChangeDoorState(EDoorState NewState);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnSetBucketInDoor"))
	void OnSetBucketOnDoor(ABucket*& Bucket);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnForceChangeDoorState"))
	void OnForceChangeDoorState(EDoorState NewState);

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);

	UFUNCTION()
	void OnBoundBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);

	UFUNCTION()
	void OnBoundEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnIntersectBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);

	UFUNCTION()
	void OnIntersectEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

#if WITH_EDITOR
	virtual void PreEditChange(UProperty* PropertyThatWillChange) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent) override;

public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnIntersect, ADoor*, AActor*);
	FOnIntersect OnBeginIntersect;
	FOnIntersect OnEndIntersect;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Casing"))
	UStaticMeshComponent* Casing;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "CountPass"))
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Bound"))
	UBoxComponent* BoundComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Intersect"))
	UBoxComponent* IntersectComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Left Point Proxy"))
	USceneComponent* LeftPointLinkProxy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Right Point Proxy"))
	USceneComponent* RightPointLinkProxy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "KeyHole"))
	USceneComponent* KeyHole;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "TrapPoint"))
	USceneComponent* TrapPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "State"))
	EDoorState m_eState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Direction Open"))
	FVector m_vDirectionOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Default Force"))
	float m_fDefaultForce;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door", meta = (DisplayName = "Block Chair"))
	AChair* m_pBlockChair;


public:
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool m_bLock;

public:

	// Sounds
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Sound", meta = (DisplayName = "Open/Close"))
	FSound m_SoundOpenClose;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Sound", meta = (DisplayName = "Clutch"))
	FSound m_SoundClutch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Sound", meta = (DisplayName = "Don't Open"))
	FSound m_SoundDontOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Sound", meta = (DisplayName = "Knock"))
	FSound m_SoundKnock;

	// Animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Animation", meta = (DisplayName = "Front Open"))
	UAnimationAsset* m_pAnimFrontOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Animation", meta = (DisplayName = "Front Close"))
	UAnimationAsset* m_pAnimFrontClose;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Animation", meta = (DisplayName = "Back Open"))
	UAnimationAsset* m_pAnimBackOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Animation", meta = (DisplayName = "Back Close"))
	UAnimationAsset* m_pAnimBackClose;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Animation", meta = (DisplayName = "Knock"))
	UAnimationAsset* m_pAnimKnock;


private:
	ANavLinkProxy* m_pNavLinkProxy;
	uint32 m_nCountPass;
	float m_fCurrentForce;
	ACharacter* m_pActionCharacter;
	ABucket* m_pBucket;
	float m_fTimeBlock;
	bool m_bChechHit;

public:
	UFUNCTION(BlueprintCallable, Category = "HelloNeighbor")
	void SetLock(bool Lock);
};
