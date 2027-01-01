// ATomato: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Tomato.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

// A tomato: thrown hard at the player it splashes his eyes (and is gone), against static geometry it splats (the
// trash mesh, fixed)
UCLASS()
class HELLONEIGHBORREBORN_API ATomato : public AFlatActor
{
	GENERATED_BODY()

public:
	ATomato();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* TomatoMesh;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* TrashMesh;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bTrash;   // 0x4E0 mask 0xFF

	// Per placement slot: splatted
	bool m_bSavedTrash[2];   // 0x4E1


private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
