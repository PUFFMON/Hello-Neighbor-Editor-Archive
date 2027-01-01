#pragma once

#include "HNTypes.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Behavior.generated.h"

class AActor;
class AFlatActor;
class AHuman;
class ATrap;
class UAnimNotify;
class UAnimSequenceBase;

enum EExitCode
{
	UNKNOWN_CODE = -1,
	SUCCESS_CODE,
	FAILED_CODE,
	BREAK_CODE,
};

enum EBehaviorType
{
	BEH_UNKNOWN,
	BEH_ATTACK,
	BEH_MOVE,
	BEH_MOVELOW,
	BEH_INTERCEPT,
	BEH_UNUSED,
	BEH_HOUSEWORK,
	BEH_HUNT,
	BEH_DEMO,
};

UCLASS()
class HELLONEIGHBORREBORN_API UBehavior : public UObject
{
	GENERATED_BODY()

public:
	UBehavior();

	virtual void BeginDestroy() override;
	virtual UWorld* GetWorld() const override;

	virtual void Create();
	virtual void Tick(float DeltaTime);
	virtual void Release();
	virtual void OnReturn(EExitCode eExitCode);
	virtual bool InTrap(ATrap* pTrap);
	virtual EBehaviorMode GetSosedMode();
	virtual bool IsStoppable();
	virtual void OnStart();
	virtual void OnDestroy();
	virtual void OnTick(float DeltaTime);
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor);
	virtual bool OnCrash(AFlatActor* pActor);
	virtual bool OnLook(AFlatActor* pActor);
	virtual bool OnEffect(ESosedEffect eEffect, AActor* pActor);
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	virtual bool OnScanChanged(bool bInterrupt);
	virtual bool OnHit(AActor* pActor);
	virtual FVector OnGetSpeed();

	void Init(UBehavior* pParent);
	void Finish(EExitCode eExitCode);
	AHuman* GetHuman();
	void SetSosedSpeed(ESpeedCharacter eSpeed);

	bool IsReleased() const { return m_eExitCode != UNKNOWN_CODE; }
	EBehaviorType GetClassType() const { return m_eClassType; }

	void NotifyAnim(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	void NotifyCrash(AFlatActor* pActor);
	void NotifyEffect(ESosedEffect eEffect, AActor* pActor);
	void NotifyNoise(const FSound& Sound, const FVector& Location, AFlatActor* pActor);
	void NotifyObjectMoved(AFlatActor* pActor);
	void NotifyScanChanged(bool bInterrupt);
	void NotifyHit(AActor* pActor);

	ASosed* m_pSosed;
	AHuman* m_pHuman;
	int32 m_nState;
	FString m_strName;
	UBehavior* m_pParent;
	uint8 Pad_58[0x8];
	EExitCode m_eExitCode;
	EBehaviorType m_eClassType;
	bool m_bStarted;
	bool m_bTickParent;
	bool m_bTickAlways;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehavior* GetChildBehavior();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	EBehaviorMode GetMode();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	bool IsInterruptable();
};

template<class T>
T* CreateBehavior(UBehavior* pParent)
{
	T* pNew = NewObject<T>();
	pNew->Init(pParent);
	ASosed::FindSosed()->PushBehavior(pNew);
	return pNew;
}

template<class T>
T* InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pParent)
{
	T* pNew = NewObject<T>();
	pNew->Init(pParent);
	ASosed* pSosed = ASosed::FindSosed();
	pSosed->CutBehaviors(pBeforeBehavior);
	verify( pSosed->InsertBehavior( pBeforeBehavior, pNew ) );
	return pNew;
}
