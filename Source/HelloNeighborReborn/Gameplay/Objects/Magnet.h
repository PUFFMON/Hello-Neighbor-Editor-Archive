// AMagnet: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Magnet.generated.h"

class AFlatActor;
class AHuman;
class UInteractiveComponent;
class UStaticMeshComponent;

// An object pulled by the magnet: its speed (size 0x10)
struct FMagnetObject
{
	AFlatActor* pActor;   // 0x0
	float fSpeed;   // 0x8
};

// A magnet the player holds and presses: it pulls a free physics object that can be magnetted (within Distance, in
// front of the player within Angle or under his aim) faster and faster (up to 4000) and holds it attached until the
// player releases it
UCLASS()
class HELLONEIGHBORREBORN_API AMagnet : public AElectric
{
	GENERATED_BODY()

public:
	AMagnet();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Distance;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Angle;   // 0x4EC

	// Pulled to the magnet; held at it
	TArray<FMagnetObject> m_Attracting;   // 0x4F0
	TArray<FMagnetObject> m_Attached;   // 0x500
	// The player using the magnet
	AHuman* m_pHuman;   // 0x510


private:
	// Bound to the interactive component (pressed and released): released, it lets the objects go
	void OnInteractChanged(AActor* pActor);
};
