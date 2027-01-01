// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "HelpStruct.generated.h"

class AActor;
class AFlatActor;
class UAnimSequenceBase;
class USkeletalMeshComponent;

UENUM(BlueprintType)
enum class EDoorState : uint8
{
	DS_OPEN UMETA(DisplayName = "Open"),
	DS_CLOSING UMETA(DisplayName = "Closing"),
	DS_CLOSE UMETA(DisplayName = "Close"),
	DS_OPENING UMETA(DisplayName = "Opening"),
};

UENUM(BlueprintType)
enum class ESpeedCharacter : uint8
{
	STEALUP UMETA(DisplayName = "StealUp"),
	WALK UMETA(DisplayName = "Walk"),
	RUN UMETA(DisplayName = "Run"),
};

UENUM(BlueprintType)
enum class ETumblerState : uint8
{
	TUMBLER_ON UMETA(DisplayName = "On"),
	TUMBLER_OFF UMETA(DisplayName = "Off"),
};

UENUM(BlueprintType)
enum class ETypeTask : uint8
{
	TV UMETA(DisplayName = "Tv"),
	DRINK UMETA(DisplayName = "Drink"),
	TOILET UMETA(DisplayName = "Toilet"),
	BATH UMETA(DisplayName = "Bath"),
	GYMNASTICS UMETA(DisplayName = "Gymnastics"),
	WASHHANDS UMETA(DisplayName = "WashHands"),
	SLEEP UMETA(DisplayName = "Sleep"),
	MOVE UMETA(DisplayName = "Move"),
	LOOKAROUND UMETA(DisplayName = "LookAround"),
	WAIT UMETA(DisplayName = "Wait"),
};

USTRUCT()
struct FScanResult
{
	GENERATED_USTRUCT_BODY()

	enum ETypeActor
	{
		UNKNOWN,
		DOOR,
		SOUND,
		LIGHT,
		FLY_OBJECT,
		CAMERA,
		TRAP,
		TUMBLER,
		FOOTPRINT,
		FLASHLIGHT,
		GENERAL_SWITCH,
	};

	float m_fValue;
	FVector m_vPos;
	UPROPERTY()
	AFlatActor* m_pObject;

	ETypeActor m_eType;
	FVector m_vVisiblePoint;

	FScanResult();
};

enum class EGroupTask
{
	GROUP_SOUND_FLYOBJECT,
	GROUP_BUG_ATTACK_SEARCH,
	GROUP_BUG_ATTACK_TRAPS,
	GROUP_FOOTPRINT,
	GROUP_DOORS,
	GROUP_GENERAL_SWITCH,
	GROUP_CHECK,
	GROUP_REPAIRS,
	MAX_GROUP,
	FIRST_GROUP = 0,
};

struct UNeighborTask
{
	enum EStatus
	{
		STATUS_CHECKOBJECT,
		STATUS_SETCAMERA,
		STATUS_SETBUCKET,
		STATUS_ANIMPOINT,
	};

	FScanResult m_ScanStruct;
	EStatus m_eStatus;
	bool m_bResetPatrul;

	UNeighborTask(const FScanResult& Object);
	UNeighborTask();
};

struct FListenSound
{
	AFlatActor* m_pSource;
	FVector m_vLocation;
	float m_fTimerReset;
	FSound m_Sound;

	FListenSound(AFlatActor* pSource, const FVector& vLocation, const FSound& Sound, float fTime);
	FListenSound();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNativeAnimNotify : public UAnimNotify
{
	GENERATED_BODY()

public:
	UNativeAnimNotify(const FObjectInitializer& Obj);

	virtual void Notify(USkeletalMeshComponent* pMeshComp, UAnimSequenceBase* pAnimation) override;
};

USTRUCT()
struct FDemoTask
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DemoTask", meta = (DisplayName = "Actor"))
	AActor* m_pActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DemoTask", meta = (DisplayName = "TimeTask"))
	float m_fTimeTask;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DemoTask", meta = (DisplayName = "Type"))
	ETypeTask m_eType;

};
