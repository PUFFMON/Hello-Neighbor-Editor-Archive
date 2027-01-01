// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Tomato.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATomato : public AFlatActor
{
	GENERATED_BODY()

public:
	ATomato();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMesh* TomatoMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMesh* TrashMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	bool bTrash;

	/** bTrash of the two remembered states, see UHelperComponent. */
	bool bSavedTrash[2];

	virtual void BeginPlay() override;

	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	void SaveTrashState(int32 Slot);
	void LoadTrashState(int32 Slot, bool bReset);
	void CompareTrashState(int32 Slot, bool& bSame);
	void SerializeTrash(FArchive& Ar);
};
