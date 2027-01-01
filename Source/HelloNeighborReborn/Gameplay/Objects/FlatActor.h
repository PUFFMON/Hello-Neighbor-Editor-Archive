// AFlatActor: size 0x4D0 in the original build, class flags 0x20900080, config Engine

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

	// The noise the object made since the Neighbor last asked (every tick): it moved away from its location point, or
	// it changed state (ChangeState), in the Neighbor's house
	virtual bool ScanNoise(FScanResult& Noise, ASosed* pSosed);
	// The game data changed (level restored or loaded): resets the change states and the location point, the blueprint
	// refreshes itself
	virtual void RefreshGameData();
	// First tick after BeginPlay
	virtual void PostBeginPlay();
	// Whether the player using this component of the object is an action (the blueprint may say no)
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent);
	// Whether the player can pick the object up
	virtual bool IsTakeable();
	// The player put the object into the inventory
	virtual void GoToInventory(AHuman* pHuman);

	UFlatComponent* GetFlatComponent();
	UActionComponent* GetActionComponent();
	// The location saved in a placement slot (m_vSavedLocation)
	FVector GetVariantLocation(int32 Index);
	// The object is as saved in a placement slot (OnTransformCheck)
	bool TransformReady(int32 Index);
	UApplyComponent* GetApplyComponent();
	UElectricComponent* GetElectricComponent();
	UHelperComponent* GetHelperComponent();
	UHideHumanComponent* GetHideHumanComponent();
	UInteractiveComponent* GetInteractiveComponent();
	UPrimitiveComponent* GetPrimitiveComponent();
	// Center of the bounds of the root primitive
	FVector GetCenter();
	// Thrown: free, a physics object, faster than 50
	bool IsFlying();
	// The object is in the Neighbor's house (his Home box)
	bool IsInHome(ASosed* pSosed);
	// No noise for a while (ASosed::OnHit)
	void SetNoiseDelay(float fDelay) { m_fNoiseDelay = fDelay; }
	// Moves the location point to the object (no noise for the move)
	void ResetLocationPoint();
	// Plays a sound of the object at its center; bNotifySosed: the Neighbor may hear it (at NoiseLocation)
	void PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed);
	void PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed, const FVector& NoiseLocation);
	void ClearChangeStates();
	void SetIdleUsed(int32 nUsed);
	void SetInspected(bool bInspected);
	void SetIsInSosedHand(bool bInHand);

	// Placement slots (0: the placement at BeginPlay), bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	// Saved games, bound to the helper component
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFlatComponent* FlatComponent;   // 0x380

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWaterComponent* WaterComponent;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHelperComponent* HelperComponent;   // 0x390

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAttacherComponent* AttacherComponent;   // 0x398

	// Broadcast when the object is destroyed (the attacher components detach)
	FSimpleMulticastDelegate OnFlatDestroyed;   // 0x3A0
	FVector m_vStartLocation;   // 0x410
	ASosed* m_pSosed;   // 0x420
	float m_fSightTimer;   // 0x428
	bool m_bSeen;   // 0x42C
	// Time since the last collision sound
	float m_fCollideTime;   // 0x430
	EFlatMode m_eSavedMode[2];   // 0x434
	FVector m_vSavedLocation[2];   // 0x438
	FRotator m_rSavedRotation[2];   // 0x450
	// Loudness of the next noise
	float m_fNoise;   // 0x468

private:
	UPROPERTY()
	ALocationPoint* m_pLocationPoint;   // 0x470

public:
	// Makes no noise (carried by the Neighbor)
	bool m_bInSosedHand;   // 0x478
	// The hunting Neighbor checks the object
	bool m_bInspected;   // 0x479
	bool m_bPostBeginPlay;   // 0x47A
	// One bit per EChangeState toggled since the Neighbor last heard the object
	uint32 m_nChangeStates;   // 0x47C
	// Times the Neighbor heard the object
	uint32 m_nHeardCount;   // 0x480
	FTransform m_StartTransform;   // 0x490
	// The Neighbor's idle tasks used the object already
	int32 m_nIdleUsed;   // 0x4C0
	// Time left without noise (running out below 0)
	float m_fNoiseDelay;   // 0x4C4
	// Ticks since the Neighbor last asked for the noise
	uint32 m_nNoiseTicks;   // 0x4C8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void ChangeState(EChangeState State);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventRefreshGameData();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnActionApply(AActor* HitActor);   // flags 0x08020800, parms 0x8

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnActionComponent();   // flags 0x08020800, parms 0x0

private:
	UFUNCTION()
	void OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit);   // flags 0x00C40401, parms 0xA8

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnTakeLeftHandle();   // flags 0x08020800, parms 0x0
};
