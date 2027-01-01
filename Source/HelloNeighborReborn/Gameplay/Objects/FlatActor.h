// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Framework/JSON.h"
#include "GameFramework/Actor.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "FlatActor.generated.h"

class ACharacter;
class ASosed;
class UApplyComponent;
class UAttacherComponent;
class UElectricComponent;
class UFlatComponent;
class UHideHumanComponent;
class UInteractiveComponent;
class UPrimitiveComponent;
class USceneComponent;
class UWaterComponent;

UENUM(BlueprintType)
enum EChangeState
{
	CS_CHANGE1 UMETA(DisplayName = "Change1"),
	CS_CHANGE2 UMETA(DisplayName = "Change2"),
	CS_CHANGE3 UMETA(DisplayName = "Change3"),
	CS_CHANGE4 UMETA(DisplayName = "Change4"),
	CS_CHANGE5 UMETA(DisplayName = "Change5"),
	CS_CHANGE6 UMETA(DisplayName = "Change6"),
	CS_CHANGE7 UMETA(DisplayName = "Change7"),
	CS_CHANGE8 UMETA(DisplayName = "Change8"),
};

struct FFlatExData
{
	const float WAIT_CHECK_FLY;
	FVector DropLocation;
	ACharacter* m_pThrowCharacter;
	float m_fWaitCheckFly;
	bool m_bPowerThrow;

	FFlatExData() : WAIT_CHECK_FLY(0.1f)
	{
		m_pThrowCharacter = nullptr;
		m_fWaitCheckFly = 0.1f;
		m_bPowerThrow = false;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API ALocationPoint : public AActor
{
	GENERATED_BODY()

public:
	ALocationPoint();
	void SetParentObject(AFlatActor* pActor);
	virtual bool IsScannerVisible(FScanResult& Result, ASosed* pSosed);

protected:
	AFlatActor* m_pParentActor;

public:
	AFlatActor* GetParentActor() const { return m_pParentActor; }

protected:

	USceneComponent* m_pSceneComponent;
};

UCLASS()
class HELLONEIGHBORREBORN_API AFlatActor : public AActor
{
	GENERATED_BODY()

public:
	AFlatActor();
	DECLARE_MULTICAST_DELEGATE(FDestroyEvent);
	virtual void BeginPlay() override;
	virtual void Destroyed() override;
	virtual void Tick(float DeltaTime) override;
	virtual bool IsScannerVisible(FScanResult& Result, ASosed* pSosed);
	virtual void RefreshGameData();
	virtual void PostBeginPlay() { }
	virtual bool IsNeedSave() const { return true; }
	virtual void Load(const FJsonObject* pJsonObject);
	virtual void LoadPost();
	virtual void Pre_Save();
	virtual void Save(FJsonObject* pJsonObject) const;

	UFUNCTION(BlueprintPure, Category = "Flat", meta = (DisplayName = "IsLoad"))
	bool IsLoad() const { return m_bLoad; }

	virtual bool IsActionComponent(UPrimitiveComponent* pComponent);
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent);
	void ResetPositionLocationPoint();

	UPrimitiveComponent* GetPrimitiveComponent() const;

	UElectricComponent* GetElectricComponent();

	UApplyComponent* GetApplyComponent();

	UFlatComponent* GetFlatComponent();

	UInteractiveComponent* GetInteractiveComponent();

	UAttacherComponent* GetAttacherComponent();

	UHideHumanComponent* GetHideHumanComponent();

	UFUNCTION(BlueprintPure, Category = "Flat", meta = (DisplayName = "IsPickUp"))
	bool IsPickUp() const { return m_bPickUp; }

	UFUNCTION(BlueprintCallable, Category = "Flat", meta = (DisplayName = "SetPickUp"))
	void SetPickUp(bool PickUp);

	FVector GetCenter();
	bool IsFlying() const;
	bool IsTaked();
	void PlaySound(const FSound& sound, bool realPlay, bool sosedNotify, const FVector& notifyLocation);
	void PlaySound(const FSound& sound, bool realPlay, bool sosedNotify);
	static AFlatActor* FindByName(const FString& name);
	float GetSuspicion() const { return m_fSuspicion; }
	bool IsIgnoreScanner() const { return m_bIgnoreScanner; }

	UFUNCTION(BlueprintCallable, Category = "Flat", meta = (DisplayName = "SetIgnoreScanner"))
	void SetIgnoreScanner(bool Ignore);

	void SetTimeIgnoreNeighborn(float fTime);
	float GetTimeIgnoreNeighborn() const { return m_fTimeIgnoreNeighborn; }
	bool IsChangeState() const { return (m_nChangeState != 0); }
	void ClearState();
	virtual void Grab(AActor* pGrabObject) { OnGrab(pGrabObject); }
	virtual void Throw(ACharacter* pCharacter);
	uint32 GetCountChanges() const { return m_nCountChanges; }
	void AddChange() { m_nCountChanges = (m_nCountChanges + 1); }
	const FTransform& GetStartTransform() const { return m_StartTransform; }
	uint32 GetIdleSelect() const { return m_nIdleSelect; }
	void SetIdleSelect(uint32 nSelect);
	bool GetIgnoreLoopSound() const { return m_bIgnoreLoopSound; }
	void SetIgnoreLoopSound(bool bIgnore);
	bool IsOverlapHeighborHome(ASosed* pSosed) const;
	bool IsPostBeginPlay() const { return m_bPostBeginPlay; }

	UFUNCTION(BlueprintImplementableEvent, Category = "Flat")
	void EventRefreshGameData();

	// Event called when MakeAction
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnActionComponent"))
	void OnActionComponent();

	// Event called when human take left handle
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnTakeLeftHandle"))
	void OnTakeLeftHandle();

	// Event called when human apply
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnActionApply"))
	void OnActionApply(AActor* HitActor);

	// Event called when character grab this actor
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnGrab"))
	void OnGrab(AActor* Character);

	// Event called when character throw this actor
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnThrow"))
	void OnThrow(ACharacter* Character);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnLoad"))
	void OnLoad(const FJSON JsonObject);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnPostLoad"))
	void OnPostLoad();

	// call before function Save()
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnPreSave"))
	void OnPreSave();

	// save object data in blueprint
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnSave"))
	void OnSave(FJSON JsonObject) const;

	UFUNCTION(BlueprintCallable, Category = "Flat")
	void ChangeState(EChangeState State);

	UFUNCTION(BlueprintCallable, Category = "Flat", meta = (DisplayName = "BeginMagnet"))
	void BeginMagnet(AActor* MagnetActor);

	UFUNCTION(BlueprintCallable, Category = "Flat", meta = (DisplayName = "EndMagnet"))
	void EndMagnet();

	UFUNCTION(BlueprintCallable, Category = "Flat", meta = (DisplayName = "AttachToMagnet"))
	void AttachToMagnet();

	UFUNCTION(BlueprintPure, Category = "Flat", meta = (DisplayName = "IsMagnets"))
	bool IsMagnets() const { return (m_pMagnetActor != nullptr); }


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnAction"))
	void OnEventAction(AActor* ActionMaker, UPrimitiveComponent* SpecialComponent);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnIsActionComponent"))
	void OnIsActionComponent(UPrimitiveComponent* Component, bool& Result);


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	UFlatComponent* FlatComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	UWaterComponent* WaterComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	UAttacherComponent* AttacherComponent;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat", meta = (DisplayName = "PickUp"))
	bool m_bPickUp;


public:
	FDestroyEvent OnDestroy;
	FFlatExData exData;

private:
	UFUNCTION()
	void OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit);


protected:
	ASosed* m_pSosed;

private:
	float lookCheck;
	bool looking;
	float noColideSoundTime;
	float m_fSuspicion;

	UPROPERTY()
	ALocationPoint* m_pLocationPoint;

	bool m_bIgnoreScanner;
	bool m_bIgnoreLoopSound;
	bool m_bPostBeginPlay;
	bool m_bLoad;
	uint32 m_nChangeState;
	uint32 m_nCountChanges;
	FTransform m_StartTransform;
	uint32 m_nIdleSelect;
	float m_fTimeIgnoreNeighborn;
	uint32 m_nFrameVisibleScanner;
	AActor* m_pMagnetActor;
};
