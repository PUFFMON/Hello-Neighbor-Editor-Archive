// Enums and structs of the HelloNeighborReborn module, from the original's reflection data (sizes in comments).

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

UENUM(BlueprintType)
enum class EDoorState : uint8
{
	DS_OPEN,
	DS_CLOSING,
	DS_CLOSE,
	DS_OPENING,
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
enum class EGlueState : uint8
{
	GS_DRY,
	GS_SCALED,
	GS_DESTROY,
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
struct FCockshotStay   // size 0x8
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Percent;   // 0x4

};

USTRUCT(BlueprintType)
struct FCockshotMoveData   // size 0x20
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShowPercent;   // 0x4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HidePercent;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BackNumber;   // 0xC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FCockshotStay> Stays;   // 0x10

};

USTRUCT(BlueprintType)
struct FDemoTask   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* m_pActor;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fTimeTask;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETypeTask m_eType;   // 0xC

};

// The fear of the player (the Neighbor near in his room): what shows it and where it is at, size 0x58
USTRUCT(BlueprintType)
struct FFearParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterial* PostProcessMaterial;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinDistance;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxDistance;   // 0xC

	// The fear when the Neighbor is at a door of the player's room
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DoorFear;   // 0x10

	// The fear (0..1) shown by the post process and a camera shake (to a random rotation, 0.03 seconds each), the fear
	// the Neighbor-near sounds follow
	float m_fFear;   // 0x14
	FRotator m_rShakeTarget;   // 0x18
	FRotator m_rShake;   // 0x24
	// Never set or read
	FRotator m_rUnused;   // 0x30
	float m_fShakeTime;   // 0x3C
	float m_fSound;   // 0x40
	// The door the Neighbor is at (its Bound box)
	ADoor* m_pSosedDoor;   // 0x48
	// The fear is on (off during the hurl out matinee)
	bool m_bFear;   // 0x50

	FFearParams()
		: PostProcessMaterial(nullptr)
		, MinDistance(400.0f)
		, MaxDistance(800.0f)
		, DoorFear(0.3f)
		, m_fShakeTime(-1.0f)
		, m_fSound(0.0f)
		, m_pSosedDoor(nullptr)
		, m_bFear(true)
	{
	}
};

USTRUCT(BlueprintType)
struct FFlatHandleData   // size 0x58
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;   // 0xC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SosedSocket;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName HumanSocket;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsTwoHands;   // 0x30 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimPickFinish;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimHolding;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimPrepareThrow;   // 0x48

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimSequence* AnimThrow;   // 0x50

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
struct FHeadData   // size 0x2C
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GreenDistance;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float YellowDistance;   // 0x4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RedDistance;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleWidth;   // 0xC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleHeight;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LoudDistance;   // 0x14

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SilentDistance;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ConcentrateTime;   // 0x1C

	// The head's rotation relative to the body (ASosed::GetHeadRotator; the head looks at ASosed::m_pHeadSeeObject)
	FRotator Rotator;   // 0x20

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
struct FLightingData   // size 0xB8
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DirLightRotation;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DirLightIntencity;   // 0xC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor DirLightColor;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DirLightTemperature;   // 0x14

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool DirLightBloom;   // 0x18 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkyLightIntencity;   // 0x1C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor SkyLightColor;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool SkySphereBySunPosition;   // 0x24 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereSunBrightness;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereCloudSpeed;   // 0x2C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereCloudOpacity;   // 0x30

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereStarsBrightness;   // 0x34

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereSunHeight;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SkySphereHorizonFalloff;   // 0x3C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereZenitColor;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereHorizonColor;   // 0x50

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereCloudColor;   // 0x60

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SkySphereOverallColor;   // 0x70

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoSunMultiplier;   // 0x80

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoFogMultiplier;   // 0x84

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDensityMultiplier;   // 0x88

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDensityOffset;   // 0x8C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDistanceScale;   // 0x90

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoAltitudeScale;   // 0x94

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDistanceOffset;   // 0x98

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoGroundOffset;   // 0x9C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoStartDistance;   // 0xA0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoSunDiscScale;   // 0xA4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AtmoDefaultBrightness;   // 0xA8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FColor AtmoDefaultLightColor;   // 0xAC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WindStrength;   // 0xB0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WindSpeed;   // 0xB4

};

USTRUCT(BlueprintType)
struct FLocrot   // size 0x18
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;   // 0xC

};

USTRUCT(BlueprintType)
struct FPaperDropData   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AChildPapep> Class;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed;   // 0x8

};

USTRUCT(BlueprintType)
struct FPaperTask   // size 0x20
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText String;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCompleted;   // 0x18 mask 0xFF

};

USTRUCT(BlueprintType)
struct FParrotAnimations   // size 0x30
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle1;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle2;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* RandIdle3;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Idle;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Croaks;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Seen;   // 0x28

};

USTRUCT(BlueprintType)
struct FPhysicsProperties   // size 0x1
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeMagnetted;   // 0x0 mask 0xFF

	FPhysicsProperties()
		: bCanBeMagnetted(false)
	{
	}
};

USTRUCT(BlueprintType)
struct FProtoData   // size 0x38
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* SleepObject;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SleepTime;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADrink* Drink;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> AutoRestore;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* HurlOut;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineeCamera;   // 0x30

};

USTRUCT(BlueprintType)
struct FRoundAward   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MinScore;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlatActor> AwardClass;   // 0x8

};

USTRUCT(BlueprintType)
struct FRoundSpawn   // size 0x30
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PauseTime;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FCockshotMoveData MoveData;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ACockshot> CockshotClass;   // 0x28

};

USTRUCT(BlueprintType)
struct FRoundData   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundSpawn> Spawns;   // 0x0

};

USTRUCT(BlueprintType)
struct FRunningGarageData   // size 0x20
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* GaragePoint;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* GarageVolume;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GarageTime;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMechanic* MechanicDoor;   // 0x18

};

USTRUCT(BlueprintType)
struct FRunningKeyData   // size 0x30
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* KeysPoint;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float KeysTime;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* KeysVolume;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<ALockpick*> KeysGroup;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;   // 0x28

};

USTRUCT(BlueprintType)
struct FRunningData   // size 0x90
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* ActivateVolume;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* StartPoint;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRunningKeyData> KeysData;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRunningGarageData> GaragesData;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlashlight> FlashlightClass;   // 0x30

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* BedPoint;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALogicVolume* BedVolume;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BedTime;   // 0x48

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABed* Bed;   // 0x50

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* EndPoint;   // 0x58

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* PlayerStartPoint;   // 0x60

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Music;   // 0x68

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Exit;   // 0x70

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* FinalTexture;   // 0x78

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* StartMatinee;   // 0x80

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineeCamera;   // 0x88

};

USTRUCT(BlueprintType)
struct FScenario1Data   // size 0xC0
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine1;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine3;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine4;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine5;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine6;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineCamera;   // 0x30

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelCar;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelStone;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelRaven;   // 0x48

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelLock;   // 0x50

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelNail;   // 0x58

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeStone;   // 0x60

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeHouse;   // 0x68

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ATasksPaper* TasksPaper;   // 0x70

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AFlatActor* Stone;   // 0x78

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ARaven* Raven;   // 0x80

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALockpick* Key;   // 0x88

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALock* Lock;   // 0x90

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ANailpuller* Crowbar;   // 0x98

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ANail* Nail;   // 0xA0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;   // 0xA8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> MoveThings;   // 0xB0

};

USTRUCT(BlueprintType)
struct FScenario2Data   // size 0xA0
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine1;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine2Part2;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* Matine3;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineTease;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineCupboard;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineEye;   // 0x30

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* MatineCamera;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> HideObjects;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* CupboardDoor;   // 0x50

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeEye;   // 0x58

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeAttack;   // 0x60

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AVolume* VolumeWalking;   // 0x68

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACupboard* Cupboard;   // 0x70

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* PreCupboardPoint;   // 0x78

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* CheckPoint;   // 0x80

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APoint* ExitPoint;   // 0x88

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALabel* LabelRun;   // 0x90

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMatineeActor* MatineeHurlOut;   // 0x98

};

USTRUCT(BlueprintType)
struct FSosedAnimations   // size 0xC8
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UAnimInstance> BaseBlueprintClass;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* OpenDoor;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* PushActor;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpStart;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpLoop;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* JumpEnd;   // 0x28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Choke;   // 0x30

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Training1;   // 0x38

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Training2;   // 0x40

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* PourFlowers;   // 0x48

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorAction;   // 0x50

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorMove;   // 0x58

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FloorStart;   // 0x60

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* OpenDoubleDoor;   // 0x68

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLookStart;   // 0x70

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLookTake;   // 0x78

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* BedLook;   // 0x80

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* KnockDoor;   // 0x88

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* SlipAndFall;   // 0x90

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Slipping;   // 0x98

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* LookAround;   // 0xA0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* CountTime;   // 0xA8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* WindowCheck;   // 0xB0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* Afraid;   // 0xB8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* FinalUnderBed;   // 0xC0

};

USTRUCT(BlueprintType)
struct FSosedPoint   // size 0x20
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DeltaRotationYaw;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;   // 0x4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString AnimName;   // 0x10

};

USTRUCT(BlueprintType)
struct FSosedSounds   // size 0x28
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Toilet;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Sleep;   // 0x8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Drink;   // 0x10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SwearSound;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* StepSound;   // 0x20

};

USTRUCT(BlueprintType)
struct FSosedTraps   // size 0x40
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AMantrap> MantrapClass;   // 0x0

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ABanana> BananaClass;   // 0x8

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ACamera> CameraClass;   // 0x10

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ABucket> BucketClass;   // 0x18

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AChair> ChairClass;   // 0x20

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<AFlatActor>> BarricadeClasses;   // 0x28

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ATomato> TomatoClass;   // 0x38

};

USTRUCT(BlueprintType)
struct FSound   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESoundCategory Category;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Sound;   // 0x8

};

USTRUCT(BlueprintType)
struct FStandPart   // size 0x40
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;   // 0xC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OpenTime;   // 0x18

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OpenSound;   // 0x20

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CloseSound;   // 0x30

	FStandPart()
		: OpenTime(0.5f)
	{
	}
};

USTRUCT(BlueprintType)
struct FSwapMaterial   // size 0x10
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 index;   // 0x0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Material;   // 0x8

};

// A change the Neighbor sees (AFlatActor::ScanNoise, ALocationPoint::ScanNoise), size 0x28
USTRUCT()
struct FScanResult
{
	GENERATED_BODY()

	float m_fLoudness;   // 0x0
	FVector m_vLocation;   // 0x4

	UPROPERTY()
	AFlatActor* m_pObject;   // 0x10

	// 1 a door, 5 a video camera, 6 a trap, 7 a TV, a switcher or a radio, 8 a footprint, 9 a flashlight, 0 the others
	int32 m_nType;   // 0x18
	// Where the object was when seen
	FVector m_vObjectLocation;   // 0x1C

	FScanResult();
	// Where the change is: its location, else the object's
	FVector GetLocation() const;
};

// What the Neighbor goes on to do about a change he saw (ASosed::m_ScanTasks), size 0x30
struct FScanTask : public FScanResult
{
	// 0 go and check it, 1 look around there, 2 check the door
	int32 m_nStage;   // 0x28
	bool m_bResetPoints;   // 0x2C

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

