// ABanana: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Banana.generated.h"

class AHuman;
class ASosed;
class UInteractiveComponent;
class UStaticMesh;
class UStaticMeshComponent;

// A banana: peeled (used while held) the player running slips on it for TimeSlipping seconds
UCLASS()
class HELLONEIGHBORREBORN_API ABanana : public AFlatActor
{
	GENERATED_BODY()

public:
	ABanana();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MeshFullBanana;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* MeshPellBanana;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeSlipping;   // 0x4E8

	AHuman* m_pHuman;   // 0x4F0
	ASosed* m_pSosed;   // 0x4F8
	// 0: whole, 1: peeled
	int32 m_nState;   // 0x500

private:
	void OnInteractChanged(AActor* pActor);

};
