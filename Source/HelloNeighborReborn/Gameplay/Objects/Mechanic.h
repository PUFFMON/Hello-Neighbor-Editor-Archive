// AMechanic: size 0x540 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "AI/Navigation/NavRelevantInterface.h"
#include "Mechanic.generated.h"

class UStaticMeshComponent;

// A part moving between its start transform (closed) and the start moved by DeltaLocation/DeltaRotation (opened)
// in ActionTime; the Neighbor's navigation pays for passing it (UNavArea_Mechanic) while bAffectNavigation
UCLASS()
class HELLONEIGHBORREBORN_API AMechanic : public AElectric, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	AMechanic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// INavRelevantInterface
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
	virtual bool IsNavigationRelevant() const override;

	void CloseInstantly();
	void OpenInstantly();
	// Remembers the start (closed) transform the first time
	void Prepare();
	// Closed (m_nState 3)
	bool IsClosed();
	// Closing or closed (m_nState 2, 3)
	bool IsClosing();
	// Opened (m_nState 4)
	bool IsOpen();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;   // 0x4F4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActionTime;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAffectNavigation;   // 0x504 mask 0xFF

	// 0: not prepared, 1: opening, 2: closing, 3: closed, 4: opened
	int32 m_nState;   // 0x508
	FVector m_vStartLocation;   // 0x50C
	FRotator m_StartRotation;   // 0x518
	// 0: closed .. 1: opened
	float m_fProgress;   // 0x52C
	// 0x530 - 0x540: nothing in the code of the game uses them
	uint8 Pad_530[0x10];
};