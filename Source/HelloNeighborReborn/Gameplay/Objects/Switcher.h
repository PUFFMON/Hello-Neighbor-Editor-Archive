#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Switcher.generated.h"

class UActionComponent;
class UStaticMeshComponent;

enum ESwitcherState
{
	SWS_ON,
	SWS_TURNING_ON,
	SWS_OFF,
	SWS_TURNING_OFF,
};

UCLASS()
class HELLONEIGHBORREBORN_API ASwitcher : public AElectric
{
	GENERATED_BODY()

public:
	ASwitcher();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool IsOnOrTurningOn() const { return m_eState == SWS_ON || m_eState == SWS_TURNING_ON; }
	bool IsOn();
	bool IsOff();
	bool IsOffOrTurningOff();
	void SwitchOn() { if (m_eState == SWS_OFF || m_eState == SWS_TURNING_OFF) m_eState = SWS_TURNING_ON; }
	void SwitchOff() { if (m_eState == SWS_ON || m_eState == SWS_TURNING_ON) m_eState = SWS_TURNING_OFF; }
	void OnLight();
	void OffLight();

	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* PartComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OffSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OnSound;

	ESwitcherState m_eState;
	bool m_bSavedOff[2];
	FVector m_vStartLocation;
	FRotator m_rStartRotation;
	float m_fProgress;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit);
};
