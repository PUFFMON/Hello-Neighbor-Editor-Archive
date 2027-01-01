// ARifleStand: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "RifleStand.generated.h"

class AFlatActor;
class UStaticMeshComponent;

// A light of the stand flickering: off for 0.05-0.1 seconds, on again, nCount more times (size 0x18)
struct FStandBlink
{
	AFlatActor* pActor;   // 0x0
	// 0: done, 1: on (until it goes off), 2: off (until it comes on)
	int32 nState;   // 0x8
	int32 nCount;   // 0xC
	float fTime;   // 0x10
};

// The stand of the shooting range rifle (RiffleDelta: where the rifle lies on it); while powered it makes its
// lights flicker (m_Blinks)
UCLASS()
class HELLONEIGHBORREBORN_API ARifleStand : public AElectric
{
	GENERATED_BODY()

public:
	ARifleStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot RiffleDelta;   // 0x4E0

	TArray<FStandBlink> m_Blinks;   // 0x4F8


};
