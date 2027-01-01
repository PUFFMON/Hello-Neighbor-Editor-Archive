#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Banana.generated.h"

class AHuman;
class ASosed;
class UInteractiveComponent;
class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABanana : public AFlatActor
{
	GENERATED_BODY()

public:
	ABanana();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MeshFullBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MeshPellBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeSlipping;

	AHuman* m_pHuman;
	ASosed* m_pSosed;
	int32 m_nState;

private:
	void OnInteractChanged(AActor* pActor);
};
