// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Banana.generated.h"

class AActor;
class ACharacter;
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
	enum EBananaMesh
	{
		FULL_BANANA,
		PEEL_BANANA,
		MAX_MESH,
	};
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif
	void SetBananaMesh(EBananaMesh eMesh);

private:
	void OnInteractChange(AActor* pInteractMaker);
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MyProperty")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MyProperty")
	UStaticMesh* MeshFullBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MyProperty")
	UStaticMesh* MeshPellBanana;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MyProperty")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MyProperty")
	float TimeSlipping;


private:
	AHuman* pHuman;
	ASosed* pSosed;
	EBananaMesh m_eCurrentMesh;
};
