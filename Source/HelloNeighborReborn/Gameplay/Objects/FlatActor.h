#pragma once

#include "HNTypes.h"
#include "FlatActor.generated.h"

class AActor;
class AHuman;
class ALocationPoint;
class ASosed;
class UActionComponent;
class UApplyComponent;
class UAttacherComponent;
class UElectricComponent;
class UFlatComponent;
class UHelperComponent;
class UHideHumanComponent;
class UInteractiveComponent;
class UPrimitiveComponent;
class UWaterComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFlatActor : public AActor
{
	GENERATED_BODY()

public:
	AFlatActor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void Destroyed() override;
	virtual void PostNetReceiveLocationAndRotation() override;

	virtual bool ScanNoise(FScanResult& Noise, ASosed* pSosed);
	virtual void RefreshGameData();
	virtual void PostBeginPlay();
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent);
	virtual bool IsTakeable();
	virtual void GoToInventory(AHuman* pHuman);

	UFlatComponent* GetFlatComponent();
	UActionComponent* GetActionComponent();
	FVector GetVariantLocation(int32 Index);
	bool TransformReady(int32 Index);
	UApplyComponent* GetApplyComponent();
	UElectricComponent* GetElectricComponent();
	UHelperComponent* GetHelperComponent();
	UHideHumanComponent* GetHideHumanComponent();
	UInteractiveComponent* GetInteractiveComponent();
	UPrimitiveComponent* GetPrimitiveComponent();
	FVector GetCenter();
	bool IsFlying();
	bool IsInHome(ASosed* pSosed);
	void SetNoiseDelay(float fDelay) { m_fNoiseDelay = fDelay; }
	void ResetLocationPoint();
	void PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed);
	void PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed, const FVector& NoiseLocation);
	void ClearChangeStates();
	void SetIdleUsed(int32 nUsed);
	void SetInspected(bool bInspected);
	void SetIsInSosedHand(bool bInHand);

	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFlatComponent* FlatComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWaterComponent* WaterComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHelperComponent* HelperComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAttacherComponent* AttacherComponent;

	FSimpleMulticastDelegate OnFlatDestroyed;
	FVector m_vStartLocation;
	ASosed* m_pSosed;
	float m_fSightTimer;
	bool m_bSeen;
	float m_fCollideTime;
	EFlatMode m_eSavedMode[2];
	FVector m_vSavedLocation[2];
	FRotator m_rSavedRotation[2];
	float m_fNoise;

private:
	UPROPERTY()
	ALocationPoint* m_pLocationPoint;

public:
	bool m_bInSosedHand;
	bool m_bInspected;
	bool m_bPostBeginPlay;
	uint32 m_nChangeStates;
	uint32 m_nHeardCount;
	FTransform m_StartTransform;
	int32 m_nIdleUsed;
	float m_fNoiseDelay;
	uint32 m_nNoiseTicks;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void ChangeState(EChangeState State);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventRefreshGameData();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnActionApply(AActor* HitActor);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnActionComponent();

private:
	UFUNCTION()
	void OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnTakeLeftHandle();
};
