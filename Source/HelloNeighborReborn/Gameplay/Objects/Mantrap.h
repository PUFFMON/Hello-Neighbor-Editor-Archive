#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Mantrap.generated.h"

class AHuman;
class ASosed;
class UActionComponent;
class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AMantrap : public AFlatActor
{
	GENERATED_BODY()

public:
	AMantrap();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void CloseTrap();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* DefuseStaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

private:
	UPROPERTY(Transient)
	UStaticMesh* ActivateStaticMesh;

public:
	int32 m_nState;
	AHuman* m_pHuman;
	ASosed* m_pSosed;
	uint8 m_nByHuman;
	bool m_bSavedSet[2];
	uint8 m_nSavedByHuman[2];

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
