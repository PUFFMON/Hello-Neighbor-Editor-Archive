#pragma once

#include "HNTypes.generated.h"

class AActor;
class ABanana;
class ABed;
class ABucket;
class ACamera;
class ACameraActor;
class AChair;
class AChildPapep;
class ACockshot;
class ACupboard;
class ADoor;
class ADrink;
class AFlashlight;
class AFlatActor;
class ALabel;
class ALock;
class ALockpick;
class ALogicVolume;
class AMantrap;
class AMatineeActor;
class AMechanic;
class ANail;
class ANailpuller;
class APoint;
class ARaven;
class ATasksPaper;
class ATomato;
class AVolume;
class UAnimInstance;
class UAnimSequence;
class UAnimationAsset;
class UMaterial;
class UMaterialInterface;
class USoundCue;
class UTexture2D;

UENUM(BlueprintType)
enum class EBehaviorMode : uint8
{
	BM_Unknown,
	BM_Idle,
	BM_Attack,
	BM_Hunt,
	BM_Script,
};

UENUM(BlueprintType)
enum EChangeState
{
	CS_CHANGE1,
	CS_CHANGE2,
	CS_CHANGE3,
	CS_CHANGE4,
	CS_CHANGE5,
	CS_CHANGE6,
	CS_CHANGE7,
	CS_CHANGE8,
};

UENUM(BlueprintType)
enum EControlPointState
{
	PS_POINT_NOT_VERIFIED,
	PS_POINT_VERIFIED,
};

enum class EDoorState : uint8
{
	DS_OPEN,
	DS_CLOSING,
	DS_CLOSE,
	DS_OPENING,
};

UENUM(BlueprintType)
enum class EMoveMode : uint8
{
	MM_Static,
	MM_Dynamic,
};

UENUM(BlueprintType)
enum class EFlatMode : uint8
{
	FM_Free,
	FM_Delete,
	FM_Fixed,
	FM_Suspend,
	FM_HumanHand,
	FM_SosedHand,
	FM_SosedBelt,
	FM_Inventory,
	FM_FixedNoCollision,
	FM_HoldNoCollision,
	FM_None,
	FM_Hold,
};

UENUM(BlueprintType)
enum class EFlatRestore : uint8
{
	FR_Never,
	FR_Always,
	FR_Default,
};

UENUM(BlueprintType)
enum class EFlatType : uint8
{
	FT_Physic,
	FT_Static,
	FT_Movable,
};

UENUM(BlueprintType)
enum EHandsState
{
	HS_EMPTY,
	HS_START_DRAG,
	HS_CATCH,
	HS_HOLD,
	HS_SWEEP,
	HS_START_THROW,
	HS_THROW,
	HS_START_CHANGE,
	HS_CHANGE,
	HS_WAIT_CHANGE,
	HS_END_CHANGE,
	HS_APPLY,
};

UENUM(BlueprintType)
enum EHumanEvent
{
	HE_ThroughPortal,
};

UENUM(BlueprintType)
enum class EInteractiveType : uint8
{
	IT_HandleOnly,
	IT_HandleAndInventory,
	IT_Independent,
	IT_PressOnly,
};

UENUM(BlueprintType)
enum class EMantrapHost : uint8
{
	MH_Sosed,
	MH_Human,
};

UENUM(BlueprintType)
enum class EMovingState : uint8
{
	MS_OPEN,
	MS_CLOSE,
	MS_OPENING,
	MS_CLOSING,
};

UENUM(BlueprintType)
namespace ENavAreaFlag
{
	enum Type
	{
		Default,
		Door,
		DoorWithChair,
		DoorWithBucket,
		Window,
		Mechanic,
		Block,
		Elevator,
		OutDoors,
		Long,
		WindowLong,
	};
}

UENUM(BlueprintType)
enum class ENeighborState : uint8
{
	NS_IDLE,
	NS_HUNT,
	NS_ATTACK,
	NS_DEMO,
	NS_TUTORIAL,
};

UENUM(BlueprintType)
enum class EPointType : uint8
{
	PT_Empty,
	PT_Important,
	PT_Barricade,
	PT_SosedStart,
};

UENUM(BlueprintType)
enum EQualityGraphics
{
	QG_LOW,
	QG_MEDIUM,
	QG_HIGH,
	QG_ULTRA,
};

UENUM(BlueprintType)
enum ERadioState
{
	RADIO_ON,
	RADIO_OFF,
};

UENUM(BlueprintType)
enum class ESosedEffect : uint8
{
	SF_Firework,
	SF_LeftObject,
};

UENUM(BlueprintType)
enum class ESosedSocket : uint8
{
	SS_Hand,
	SS_Belt,
};

UENUM(BlueprintType)
enum class ESoundCategory : uint8
{
	FSC_Silent,
	FSC_Loud,
	FSC_Danger,
};

UENUM(BlueprintType)
enum class ESpeedCharacter : uint8
{
	STEALUP,
	WALK,
	RUN,
};

UENUM(BlueprintType)
enum ETrapState
{
	TS_OPEN,
	TS_CLOSE,
	TS_OPENING,
	TS_CLOSING,
	TS_GRAB,
	TS_CLOSING_GRAB,
};

UENUM(BlueprintType)
enum class ETumblerState : uint8
{
	TUMBLER_ON,
	TUMBLER_OFF,
};

UENUM(BlueprintType)
enum class ETypeTask : uint8
{
	TV,
	DRINK,
	TOILET,
	BATH,
	GYMNASTICS,
	WASHHANDS,
	SLEEP,
	MOVE,
	LOOKAROUND,
	WAIT,
};

UENUM(BlueprintType)
enum class EVisibleLevel : uint8
{
	VL_None,
	VL_Green,
	VL_Yellow,
	VL_Red,
};

UENUM(BlueprintType)
enum class EVolumeType : uint8
{
	VT_NoVisible,
	VT_HumanHouse,
	VT_Empty,
};

UENUM(BlueprintType)
enum class EWaterMode : uint8
{
	WM_Liquid,
	WM_Ice,
	WM_Disabled,
};

UENUM(BlueprintType)
enum class EWaterReaction : uint8
{
	WR_Heavy,
	WR_Floating,
	WR_Drifting,
	WR_Ignore,
};

USTRUCT(BlueprintType)
struct FCockshotStay
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Percent;
};

USTRUCT(BlueprintType)
struct FCockshotMoveData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShowPercent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HidePercent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BackNumber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FCockshotStay> Stays;
};

USTRUCT(BlueprintType)
struct FDemoTask
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* m_pActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fTimeTask;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETypeTask m_eType;
};

USTRUCT(BlueprintType)
struct FFearParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterial* PostProcessMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxDistance;

	float m_fFear;
	FRotator m_rShakeTarget;
	FRotator m_rShake;
	FRotator m_rUnused;
	float m_fShakeTime;
	float m_fSound;
	ADoor* m_pSosedDoor;
	bool m_bFear;

	FFearParams()
		: PostProcessMaterial(nullptr)
		, MinDistance(400.0f)
		, MaxDistance(800.0f)
		, m_fShakeTime(-1.0f)
		, m_fSound(0.0f)
		, m_pSosedDoor(nullptr)
		, m_bFear(true)
	{
	}
};

USTRUCT(BlueprintType)
struct FFlatHandleData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SosedSocket;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName HumanSocket;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsTwoHands;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimPickFinish;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimHolding;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimPrepareThrow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimThrow;

	FFlatHandleData()
		: SosedSocket(TEXT("stool"))
		, HumanSocket(TEXT("Skt_None"))
		, IsTwoHands(false)
		, AnimPickFinish(nullptr)
		, AnimHolding(nullptr)
		, AnimPrepareThrow(nullptr)
		, AnimThrow(nullptr)
	{
	}
};

USTRUCT(BlueprintType)
struct FHeadData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GreenDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float YellowDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RedDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleWidth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LoudDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SilentDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ConcentrateTime;

	FRotator Rotator;

	FHeadData()
		: GreenDistance(6000.0f)
		, YellowDistance(3000.0f)
		, RedDistance(1000.0f)
		, AngleWidth(120.0f)
		, AngleHeight(90.0f)
		, LoudDistance(500.0f)
		, SilentDistance(200.0f)
		, ConcentrateTime(2.0f)
		, Rotator(FRotator::ZeroRotator)
	{
	}
};

USTRUCT(BlueprintType)
struct FLightingData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DirLightRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DirLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor DirLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DirLightTemperature;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool DirLightBloom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkyLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor SkyLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool SkySphereBySunPosition;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereSunBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereCloudSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereCloudOpacity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereStarsBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereSunHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereHorizonFalloff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereZenitColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereHorizonColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereCloudColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereOverallColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoSunMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoFogMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDensityMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDensityOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDistanceScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoAltitudeScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDistanceOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoGroundOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoStartDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoSunDiscScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDefaultBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor AtmoDefaultLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WindStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WindSpeed;
};

USTRUCT(BlueprintType)
struct FLocrot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;
};

USTRUCT(BlueprintType)
struct FPaperDropData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AChildPapep> Class;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed;
};

USTRUCT(BlueprintType)
struct FPaperTask
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText String;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCompleted;
};

USTRUCT(BlueprintType)
struct FParrotAnimations
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Croaks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Seen;
};

USTRUCT(BlueprintType)
struct FPhysicsProperties
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeMagnetted;

	FPhysicsProperties()
		: bCanBeMagnetted(false)
	{
	}
};

USTRUCT(BlueprintType)
struct FProtoData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* SleepObject;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SleepTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADrink* Drink;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> AutoRestore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* HurlOut;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineeCamera;
};

USTRUCT(BlueprintType)
struct FRoundAward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MinScore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlatActor> AwardClass;
};

USTRUCT(BlueprintType)
struct FRoundSpawn
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PauseTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FCockshotMoveData MoveData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ACockshot> CockshotClass;
};

USTRUCT(BlueprintType)
struct FRoundData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundSpawn> Spawns;
};

USTRUCT(BlueprintType)
struct FRunningGarageData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* GaragePoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* GarageVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GarageTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMechanic* MechanicDoor;
};

USTRUCT(BlueprintType)
struct FRunningKeyData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* KeysPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float KeysTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* KeysVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<ALockpick*> KeysGroup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;
};

USTRUCT(BlueprintType)
struct FRunningData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* ActivateVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* StartPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRunningKeyData> KeysData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRunningGarageData> GaragesData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlashlight> FlashlightClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* BedPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* BedVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BedTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABed* Bed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* EndPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* PlayerStartPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Music;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Exit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* FinalTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* StartMatinee;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineeCamera;
};

USTRUCT(BlueprintType)
struct FScenario1Data
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine6;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelCar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelStone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelRaven;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelLock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelNail;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeStone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeHouse;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ATasksPaper* TasksPaper;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* Stone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ARaven* Raven;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALockpick* Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALock* Lock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ANailpuller* Crowbar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ANail* Nail;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> MoveThings;
};

USTRUCT(BlueprintType)
struct FScenario2Data
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2Part2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineTease;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineCupboard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineEye;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> HideObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* CupboardDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeEye;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeAttack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeWalking;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACupboard* Cupboard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* PreCupboardPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* CheckPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* ExitPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelRun;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineeHurlOut;
};

USTRUCT(BlueprintType)
struct FSosedAnimations
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> BaseBlueprintClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* OpenDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* CloseDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Choke;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Training1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Training2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* PourFlowers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* OpenDoubleDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLookStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLookTake;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* KnockDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* SlipAndFall;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Slipping;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* LookAround;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* CountTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* DrinkStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* DrinkLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* DrinkEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* WindowCheck;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Afraid;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FinalUnderBed;
};

USTRUCT(BlueprintType)
struct FSosedPoint
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DeltaRotationYaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString AnimName;
};

USTRUCT(BlueprintType)
struct FSosedSounds
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Toilet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Sleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Drink;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SwearSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* StepSound;
};

USTRUCT(BlueprintType)
struct FSosedTraps
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AMantrap> MantrapClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ABanana> BananaClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ACamera> CameraClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ABucket> BucketClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AChair> ChairClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<AFlatActor>> BarricadeClasses;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ATomato> TomatoClass;
};

USTRUCT(BlueprintType)
struct FSound
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESoundCategory Category;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Sound;
};

USTRUCT(BlueprintType)
struct FStandPart
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OpenTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CloseSound;

	FStandPart()
		: OpenTime(0.5f)
	{
	}
};

USTRUCT(BlueprintType)
struct FSwapMaterial
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Index;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Material;
};

struct FScanResult
{
	float m_fLoudness;
	FVector m_vLocation;

	UPROPERTY()
	AFlatActor* m_pObject;

	int32 m_nType;
	FVector m_vObjectLocation;

	FScanResult();
	FVector GetLocation() const;
};

struct FScanTask : public FScanResult
{
	int32 m_nStage;
	bool m_bResetPoints;

	explicit FScanTask(const FScanResult& Result)
		: FScanResult(Result)
		, m_nStage(0)
		, m_bResetPoints(false)
	{
	}
	FScanTask(const FScanResult& Result, int32 InStage, bool bInResetPoints)
		: FScanResult(Result)
		, m_nStage(InStage)
		, m_bResetPoints(bInResetPoints)
	{
	}
};

