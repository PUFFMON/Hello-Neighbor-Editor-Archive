// AWindow: size 0x590 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Window.generated.h"

class ANavLinkProxy;
class ASosed;
class UAnimationAsset;
class UDestructibleMesh;
class UStaticMeshComponent;

// An object that just broke a glass part (size 0x10)
struct FWindowHit
{
	AActor* pActor;   // 0x0
	float fTime;   // 0x8
};

// A window: up to 3 glass parts objects break (a destructible shatters in place of the glass) and boards; at the first
// tick it builds the Neighbor's points in front of its glass parts (along its room's direction out), and while he
// attacks (not boarded) nav links through the glass parts that are high enough (long ones when a side has no floor)
UCLASS()
class HELLONEIGHBORREBORN_API AWindow : public AFlatActor
{
	GENERATED_BODY()

public:
	AWindow();

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;

	// An object hit the window: the glass part it hit breaks (once in 0.7 seconds)
	void OnCrash(AActor* pActor, const FVector& NormalImpulse, UPrimitiveComponent* pComponent);
	// Puts the boards on the window (shown, blocking) or takes them off
	void SetBoarded(bool bNewBoarded);
	// Breaks a glass part (bBySosed: the Neighbor is not told) or puts it back
	void SetCrashed(int32 Index, bool bCrashed, bool bBySosed);
	bool GetCrashed(int32 index);
	UStaticMeshComponent* GetGlass(int32 Index);
	// The glass parts in use: the first ones with a mesh
	int32 GetGlassesCount();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent1;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent2;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent3;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent1;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent2;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent3;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh1;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh2;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh3;   // 0x510

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBoarded;   // 0x518 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed1;   // 0x519 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed2;   // 0x51A mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed3;   // 0x51B mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaCenterPoint;   // 0x51C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x528

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimCheck;   // 0x538

	// The nav links through the glass parts for the Neighbor while he attacks
	TArray<ANavLinkProxy*> m_NavLinks;   // 0x540
	ASosed* m_pSosed;   // 0x550
	// No nav links built (built at the next attack)
	bool m_bNoLinks;   // 0x558
	// The objects that just broke a glass part (for 0.7 seconds they break no other)
	TDoubleLinkedList<FWindowHit> m_HitActors;   // 0x560
	// The Neighbor's points at the window built (first tick)
	bool m_bPointsBuilt;   // 0x580
	bool m_bSavedBoarded[2];   // 0x581
	bool m_bSavedCrashed1[2];   // 0x583
	bool m_bSavedCrashed2[2];   // 0x585
	bool m_bSavedCrashed3[2];   // 0x587

private:
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
