// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Behavior.generated.h"

class AActor;
class AFlatActor;
class AHuman;
class ASosed;
class ATrap;
class UAnimNotify;
class UAnimSequenceBase;
class UWorld;

UENUM(BlueprintType)
enum class EBehaviorMode : uint8
{
	BM_Unknown UMETA(DisplayName = "Unknown"),
	BM_Idle UMETA(DisplayName = "Idle"),
	BM_Attack UMETA(DisplayName = "Attack"),
	BM_Hunt UMETA(DisplayName = "Hunt"),
	BM_Script UMETA(DisplayName = "Script"),
};

UENUM(BlueprintType)
enum class ESosedEffect : uint8
{
	SF_Firework UMETA(DisplayName = "Firework"),
	SF_LeftObject UMETA(DisplayName = "LeftObject"),
};

UENUM(BlueprintType)
enum class ESosedSocket : uint8
{
	SS_Hand UMETA(DisplayName = "Hand"),
	SS_Belt UMETA(DisplayName = "Belt"),
};

enum class EBehaviorState
{
	BS_UNKNOWN,
	BS_FIRST_HIT,
	BS_WAIT,
	BS_SEARCH,
	BS_MOVE,
	BS_LAST_HIT,
	BS_MOVING,
	BS_MOVING_IMPROVISATION,
	BS_TRY_TARGET_STATIC,
	BS_TRY_TARGET_DYNAMIC,
	BS_WAIT_ACTION,
	BS_WINDOW,
	BS_ELEVATOR,
	BS_TO_TARGET,
	BS_TO_STAND,
	BS_OPEN,
	BS_CLOSE,
	BS_TAKE_OBJECT,
	BS_MOVE_OBJECT,
	BS_START,
	BS_LOOP,
	BS_END,
	BS_RETURN,
	BS_SLEEP,
	BS_TO_OBJECT,
	BS_SLEEP_START,
	BS_SLEEP_LOOP,
	BS_SLEEP_END,
	BS_ACTION,
	BS_LOOK,
	BS_AFRAID,
	BS_MOVE_VISIB,
	BS_MOVE_NOVISIB,
	BS_LOOKAROUND,
	BS_PATRUL_ON_CONTROL_POINTS,
	BS_CHECK,
	BS_CHECK_LOCATION,
	BS_CHECK_WINDOW,
	BS_CHECK_CUPBOARD,
	BS_CHECK_BED,
	BS_CHECK_HIDE,
	BS_CHECK_DOOR,
	BS_CHECK_TUMBLER,
	BS_LAST_ACTION,
	BS_ENDLESS_WAIT,
	BS_IN_TRAP,
	BS_SETTRAP,
	BS_MOVE_TO_POINT,
	BS_KNOCK_CHECK,
	BS_KNOCK_DO,
	BS_EXECUTE_TASK,
	BS_PREHUNT,
	BS_DOOR,
	BS_JUMP,
	BS_LADDER,
};

enum class EBehaviorExitCode
{
	UNKNOWN_CODE = -1,
	CODE_OK = 0,
	CODE_FAILED = 1,
	CODE_DESTROY = 2,
};

enum class EBehaviorClassType
{
	BEH_UNKNOWN,
	BEH_ATTACK,
	BEH_MOVE,
	BEH_MOVELOW,
	BEH_INTERCEPT,
	BEH_CHECK,
	BEH_HOUSEWORK,
	BEH_HUNT,
	BEH_DEMO,
	BEH_CHECK_BED,
	BEH_CHECK_CUPBOARD,
};

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehavior : public UObject
{
	GENERATED_BODY()

public:
	UBehavior();

	virtual void BeginDestroy() override;
	virtual void Create(AActor* pActor);
	virtual void Tick(float DeltaTime);
	virtual void Release();
	virtual void Finish(EBehaviorExitCode eExitCode);
	virtual void OnRelease(EBehaviorExitCode eExitCode);
	bool IsReleased() const;
	void DestroyBehavior();
	FVector GetVelocity();
	ASosed* GetSosed();
	AHuman* GetHuman();
	FString GetDebugHierarchi();
	virtual UWorld* GetWorld() const override;
	void NotifyListen(const FSound& sound, const FVector& location, AFlatActor* pSource);
	void NotifyCollide(AFlatActor* pObject);
	void NotifyLook(AFlatActor* pObject);
	void NotifyHide(AFlatActor* pObject);
	void NotifyEffect(ESosedEffect effect, AFlatActor* pSource);
	void NotifyAnim(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation);
	void NotifyAddNewTask(bool bNeedRunTask);
	void NotifyHitObject(const AActor* pObject);
	virtual bool InTrap(ATrap* pTrap);
	void SetSosedSpeed(ESpeedCharacter eSpeed);
	EBehaviorClassType GetClassType() const { return m_eClassType; }
	void SetClassType(EBehaviorClassType eClassType);
	void UpdateLaunchedBehavior();
	bool IsUpdateAlways() const { return m_bUpdateAlways; }
	void UpdateAlways();

	// bluprint function
	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehavior* GetChildBehavior();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	EBehaviorMode GetMode();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	bool IsInterruptable();


	template<class T> friend T* CreateBehavior(UBehavior* pLaunchedBehavior);
	template<class T> friend T* InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pLaunchedBehavior);

protected:
	void Init(UBehavior* pLaunchedBehavior);
	void SetDebugName(const FString& _debugName);
	virtual EBehaviorMode GetSelfMode();
	virtual bool IsSelfInterruptable();
	virtual void OnStart();
	virtual void OnDestroy() { }
	virtual void OnTick(float DeltaTime) { }
	virtual bool OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource) { return false; }
	virtual bool OnCollide(AFlatActor* pObject) { return false; }
	virtual bool OnLook(AFlatActor* pObject) { return false; }
	virtual bool OnHide(AFlatActor* pObject) { return false; }
	virtual bool OnEffect(ESosedEffect effect, AFlatActor* pSource) { return false; }
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) { return false; }
	virtual bool OnAddNewTask(bool bNeedRunTask) { return false; }
	virtual bool OnHitObject(const AActor* pObject) { return false; }
	virtual FVector OnGetVelocity();
	EBehaviorState GetState() const { return m_eState; }
	void SetState(EBehaviorState eState);
	ASosed* m_pSosed;
	AHuman* m_pHuman;
	EBehaviorState m_eState;
	FString m_srDebugName;

	UBehavior* m_pLaunchedBehavior;

	UBehavior* m_pSubBehavior;

	EBehaviorExitCode m_eExitCode;
	EBehaviorClassType m_eClassType;
	bool m_bInitParams;
	bool m_bUpdateLaunchedBehavior;
	bool m_bUpdateAlways;
};
