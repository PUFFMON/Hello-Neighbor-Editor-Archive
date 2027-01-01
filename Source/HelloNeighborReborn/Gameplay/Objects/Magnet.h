#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Magnet.generated.h"

class AFlatActor;
class AHuman;
class UInteractiveComponent;
class UStaticMeshComponent;

struct FMagnetObject
{
	AFlatActor* pActor;
	float fSpeed;
};

UCLASS()
class HELLONEIGHBORREBORN_API AMagnet : public AElectric
{
	GENERATED_BODY()

public:
	AMagnet();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Distance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Angle;

	TArray<FMagnetObject> m_Attracting;
	TArray<FMagnetObject> m_Attached;
	AHuman* m_pHuman;

private:
	void OnInteractChanged(AActor* pActor);
};
