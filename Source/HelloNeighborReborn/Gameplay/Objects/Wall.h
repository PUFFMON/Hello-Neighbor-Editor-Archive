// AWall: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Wall.generated.h"

class UStaticMeshComponent;

// A piece of wall held in place (FM_Hold) until a perforator drills it out: it slides out 50 units, falls free and is
// deleted a second later
UCLASS()
class HELLONEIGHBORREBORN_API AWall : public AFlatActor
{
	GENERATED_BODY()

public:
	AWall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsTakeable() override;

	// Drills the piece out along Direction (only while held in place)
	void Drill(const FVector& Direction);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	// 0: in place, 1: sliding out, 2: falling (deleted when m_fTimer runs out)
	int32 m_nState;   // 0x4D0
	FVector m_vDirection;   // 0x4D4
	float m_fDistance;   // 0x4E0
	float m_fTimer;   // 0x4E4

};
