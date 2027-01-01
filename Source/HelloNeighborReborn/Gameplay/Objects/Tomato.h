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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* TomatoMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* TrashMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bTrash;

	bool m_bSavedTrash[2];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
