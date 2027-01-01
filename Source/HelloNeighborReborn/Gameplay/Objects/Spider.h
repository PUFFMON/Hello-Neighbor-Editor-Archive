// ASpider: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Spider.generated.h"

class AHuman;
class AStand;
class UStaticMeshComponent;

// A spider: placed in a stand (a drawer), it jumps at the player's face when the drawer opens near him
UCLASS()
class HELLONEIGHBORREBORN_API ASpider : public AFlatActor
{
	GENERATED_BODY()

public:
	ASpider();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Finds the stand (and its part) the spider is in
	void CheckDrawer();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound AttackSound;   // 0x4D0

	// 0: to check, 1: free, 2: in a stand, 3: jumping at the player
	int32 m_nState;   // 0x4E0
	AStand* m_pStand;   // 0x4E8
	// The part of the stand it is in (-1: any)
	int32 m_nPart;   // 0x4F0
	AHuman* m_pHuman;   // 0x4F8

};
