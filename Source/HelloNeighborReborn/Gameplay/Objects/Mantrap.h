// AMantrap: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Mantrap.generated.h"

class AHuman;
class ASosed;
class UActionComponent;
class UStaticMesh;
class UStaticMeshComponent;

// A mantrap: closed at the start (DefuseStaticMesh), the player sets it (ActivateStaticMesh, the mesh it was placed
// with); a thrown physics object closes it (Sound, the Neighbor hears it unless the player set it)
UCLASS()
class HELLONEIGHBORREBORN_API AMantrap : public AFlatActor
{
	GENERATED_BODY()

public:
	AMantrap();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Snaps shut
	void CloseTrap();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* DefuseStaticMesh;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4E0

private:
	UPROPERTY(Transient)
	UStaticMesh* ActivateStaticMesh;   // 0x4F0

public:
	// 0: set, 1: closed
	int32 m_nState;   // 0x4F8
	AHuman* m_pHuman;   // 0x500
	ASosed* m_pSosed;   // 0x508
	// The player set it (a byte: copied to and from the slots as is)
	uint8 m_nByHuman;   // 0x510
	// Per placement slot: set, set by the player
	bool m_bSavedSet[2];   // 0x511
	uint8 m_nSavedByHuman[2];   // 0x513


private:
	// The player sets it
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
