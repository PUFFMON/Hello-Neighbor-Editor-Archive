#pragma once

#include "Gameplay/Objects/Electric.h"
#include "RifleStand.generated.h"

class AFlatActor;
class UStaticMeshComponent;

struct FStandBlink
{
	AFlatActor* pActor;
	int32 nState;
	int32 nCount;
	float fTime;
};

UCLASS()
class HELLONEIGHBORREBORN_API ARifleStand : public AElectric
{
	GENERATED_BODY()

public:
	ARifleStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot RiffleDelta;

	TArray<FStandBlink> m_Blinks;
};
