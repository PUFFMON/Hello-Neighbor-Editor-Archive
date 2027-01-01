// ASwitcher: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Switcher.generated.h"

class UActionComponent;
class UStaticMeshComponent;

// The state of a switcher
enum ESwitcherState
{
	SWS_ON,
	SWS_TURNING_ON,
	SWS_OFF,
	SWS_TURNING_OFF,
};

// A light switch: its part moves by Delta in Time seconds; the electric component is enabled while it is on
UCLASS()
class HELLONEIGHBORREBORN_API ASwitcher : public AElectric
{
	GENERATED_BODY()

public:
	ASwitcher();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool IsOnOrTurningOn() const { return m_eState == SWS_ON || m_eState == SWS_TURNING_ON; }
	// SWS_ON
	bool IsOn();
	// SWS_OFF
	bool IsOff();
	// SWS_OFF or SWS_TURNING_OFF
	bool IsOffOrTurningOff();
	void SwitchOn() { if (m_eState == SWS_OFF || m_eState == SWS_TURNING_OFF) m_eState = SWS_TURNING_ON; }
	void SwitchOff() { if (m_eState == SWS_ON || m_eState == SWS_TURNING_ON) m_eState = SWS_TURNING_OFF; }
	void OnLight();
	void OffLight();

	// Placement slots, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* PartComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot Delta;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OffSound;   // 0x510

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OnSound;   // 0x520

	ESwitcherState m_eState;   // 0x530
	// Per placement slot: off
	bool m_bSavedOff[2];   // 0x534
	// Relative placement of the part at BeginPlay (off)
	FVector m_vStartLocation;   // 0x538
	FRotator m_rStartRotation;   // 0x544
	// 0: off, 1: on
	float m_fProgress;   // 0x550

private:
	// Bound to ActionComponent
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	// Bound to the FlatComponent: a bullet toggles the electricity
	void OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit);
};
