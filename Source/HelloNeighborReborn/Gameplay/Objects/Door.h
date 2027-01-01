// ADoor: size 0x5C0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Door.generated.h"

class AActor;
class ABucket;
class AChair;
class ANavLinkProxy;
class UActionComponent;
class UAnimationAsset;
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A door: the blueprint moves its wing by its physics (m_fCurrentForce) as the state goes (OnChangeDoorState). A nav
// link lets the Neighbor through; a chair under the handle or a lock keeps it closed (m_SoundDontOpen), a bucket can be
// set on it, both change the link's area. The player going through it counts (m_nCountPass); the Neighbor at it shows
// in the player's fear (BoundComponent, FFearParams::m_pSosedDoor).
UCLASS()
class HELLONEIGHBORREBORN_API ADoor : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// A chair under the handle of the closed door (null: none): the nav link's area follows
	void SetBlockChair(AChair* pChair);
	// A bucket set on the door (null: none): the nav link's area follows
	void SetBucket(ABucket* pBucket);
	// The bucket set on the closed door (the blueprint makes it), the bucket on it
	ABucket* TrySetBucket();
	// The chair under the handle
	AChair* GetBlockChair() const { return m_pBlockChair; }
	const FVector& GetDirectionOpen() const { return m_vDirectionOpen; }
	float GetDefaultForce() const { return m_fDefaultForce; }
	// What the player looks through
	USceneComponent* GetKeyHole() const { return KeyHole; }
	// The ends of the nav link
	FVector GetLeftPoint() const { return LeftPointLinkProxy->GetComponentLocation(); }
	FVector GetRightPoint() const { return RightPointLinkProxy->GetComponentLocation(); }
	// The nav link is blocked for a while
	void SetBlockTime(float fTime);
	// The direction the door's front faces
	FVector GetFrontVector();
	// A location is in front of the door
	bool CheckFront(const FVector& Location);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Casing;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoundComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* LeftPointLinkProxy;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* RightPointLinkProxy;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* KeyHole;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDoorState m_eState;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector m_vDirectionOpen;   // 0x50C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fDefaultForce;   // 0x518

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AChair* m_pBlockChair;   // 0x520

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool m_bLock;   // 0x528 mask 0xFF

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOpenClose;   // 0x530

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundClutch;   // 0x540

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundDontOpen;   // 0x550

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundKnock;   // 0x560

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimFrontOpen;   // 0x570

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimFrontClose;   // 0x578

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimBackOpen;   // 0x580

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimBackClose;   // 0x588

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimKnock;   // 0x590

	// The nav link through the door
	ANavLinkProxy* m_pNavLink;   // 0x598
	// The player entered the door's box
	uint32 m_nCountPass;   // 0x5A0
	float m_fCurrentForce;   // 0x5A4
	// Who changed the state last
	ACharacter* m_pPawn;   // 0x5A8
	ABucket* m_pBucket;   // 0x5B0
	// The nav link's area goes back to the door's when it runs out (the Neighbor pushing the door: UBehDoor)
	float m_fBlockTime;   // 0x5B8

private:
	// Bound to ActionComponent
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	float GetCurrentForce() const { return m_fCurrentForce; }   // flags 0x54020401, parms 0x4

	UFUNCTION(BlueprintPure, Category = "Default")
	EDoorState GetDoorState() const { return m_eState; }   // flags 0x54020401, parms 0x1

	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsBlockChair() const { return m_pBlockChair != nullptr; }   // flags 0x54020401, parms 0x1

	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsLock() const { return m_bLock; }   // flags 0x54020401, parms 0x1

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetDoorState(EDoorState State, ACharacter* Pawn, float Force);   // flags 0x04020401, parms 0x18

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetLock(bool Lock) { m_bLock = Lock; }   // flags 0x04020401, parms 0x1


protected:
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);   // flags 0x00480401, parms 0xA8

	UFUNCTION()
	void OnBoundBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);   // flags 0x00480401, parms 0xA8

	UFUNCTION()
	void OnBoundEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);   // flags 0x00080401, parms 0x20

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeDoorState(EDoorState NewState);   // flags 0x08080800, parms 0x1

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnEventAction(AActor* ActionMaker, UPrimitiveComponent* SpecialComponent);   // flags 0x08080800, parms 0x10

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnIsActionComponent(UPrimitiveComponent* Component, bool& Result);   // flags 0x08480800, parms 0x10

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnSetBucketOnDoor(ABucket*& Bucket);   // flags 0x08480800, parms 0x8

public:
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent) override;
};
