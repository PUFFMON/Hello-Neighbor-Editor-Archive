// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Tomato.generated.h"

class AActor;
class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATomato : public AFlatActor
{
	GENERATED_BODY()

public:
	ATomato();
	void SetTrash(bool trashed);

private:
	void OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMesh* TomatoMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	UStaticMesh* TrashMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tomato")
	bool bTrash;
};
