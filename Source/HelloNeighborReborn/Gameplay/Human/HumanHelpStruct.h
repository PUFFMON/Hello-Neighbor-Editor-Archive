// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "HumanHelpStruct.generated.h"

class AActor;
class ABed;
class ACupboard;
class ADoor;
class ALadder;
class ATrap;
class AWindow;

struct FBananaStruct
{
	float m_fTotatlTimeSlipping;
	float m_fTimeSlipping;
	FVector m_vSlideDir;
	AActor* m_pObjectBanana;

	FBananaStruct(float Param0, const FVector& Param1, AActor* Param2)
	{
		m_fTotatlTimeSlipping = Param0;
		m_fTimeSlipping = 0.0f;
		m_vSlideDir = Param1;
		m_pObjectBanana = Param2;
	}
};

struct FMantrap
{
	ATrap* m_pTrap;
	TArray<float> m_CountClicksSpaces;

	FMantrap() { m_pTrap = nullptr; }
};

// FEvadeParams
USTRUCT()
struct FEvadeParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EvadeParams")
	int32 m_nCountPress;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EvadeParams")
	float m_fTimePress;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EvadeParams")
	float m_fTimeEscape;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EvadeParams")
	float m_fForceImpulse;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EvadeParams")
	float m_fWaitTimeCatch;
	float m_fTimerEscape;
	TArray<float> m_CountClicks;
	float m_fTimerWaitTimeCatch;

	FEvadeParams()
	{
		m_nCountPress = 4;
		m_fTimePress = 2.0f;
		m_fTimeEscape = 16.0f;
		m_fForceImpulse = 6.0f;
		m_fWaitTimeCatch = 5.0f;
		m_fTimerEscape = 0.0f;
		m_fTimerWaitTimeCatch = 0.0f;
	}
};

// FInvisibilityParams
USTRUCT()
struct FInvisibilityParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InvisibilityParams", meta = (DisplayName = "TimeNotMove"))
	float m_fTimeNotMove;

	float m_fTimerNotMove;

	FInvisibilityParams()
	{
		m_fTimeNotMove = 2.0f;
		m_fTimerNotMove = 0.0f;
	}
};

// FEmissionParams
USTRUCT()
struct FEmissionParams
{
	GENERATED_USTRUCT_BODY()

	enum EEmisiveState
	{
		LIGHT_OFF,
		LIGHT_INCREASE,
		LIGHT_ON,
		LIGHT_DECREASE,
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EmissionParams", meta = (DisplayName = "TimeNotMove"))
	float m_fTimeMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EmissionParams", meta = (DisplayName = "LightIntensity"))
	float m_fLightIntensity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EmissionParams", meta = (DisplayName = "TimeChangeLight"))
	float m_fTimeChangeLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EmissionParams", meta = (DisplayName = "LenghtLight"))
	float m_fTimeLenghtLight;

	UPROPERTY(BlueprintReadOnly, Category = "EmissionParams", meta = (DisplayName = "TimerMove"))
	float m_fTimerMove;

	float m_fTimer;
	float m_fSensivityValue;
	EEmisiveState m_eState;

	FEmissionParams()
	{
		m_fTimeMove = 1.3f;
		m_fLightIntensity = 3000.0f;
		m_fTimeChangeLight = 3.0f;
		m_fTimeLenghtLight = 10.0f;
		m_fTimerMove = 0.0f;
		m_fTimer = 0.0f;
		m_fSensivityValue = 0.0f;
		m_eState = LIGHT_OFF;
	}
};

// FDoubleJumpParams
USTRUCT()
struct FDoubleJumpParams
{
	GENERATED_USTRUCT_BODY()

	bool m_bDoubleJump;

	FDoubleJumpParams() { m_bDoubleJump = false; }
};

// FPowerThrowParams
USTRUCT()
struct FPowerThrowParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerThrowParams", meta = (DisplayName = "TimeWait"))
	float m_fTimeWait;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerThrowParams", meta = (DisplayName = "Power"))
	int32 m_nPower;

	float m_fTimerWait;
	bool m_bShowEffect;

	FPowerThrowParams()
	{
		m_fTimeWait = 3.0f;
		m_nPower = 3;
		m_fTimerWait = 0.0f;
		m_bShowEffect = true;
	}
};

struct FCamera
{
	enum E_STATE
	{
		ES_NONE,
		ES_SHAKE,
	};

	E_STATE state;
	float angle;
	float amplitude;
	FRotator srcRotation;
};

struct FCupboard
{
	enum E_STATE
	{
		ES_TO_CENTER,
		ES_ROTATION,
		ES_INNER,
		ES_OUT,
	};

	E_STATE state;
	ACupboard* pCupboard;
	FVector tgrLocation;
	FVector inputMovement;
};

struct FUnderBed
{
	enum EState
	{
		IN_DOWN,
		IN_FORWARD,
		HIDE,
		RESEARCH,
		OUT_FORWARD,
		OUT_UP,
		OUT_BED,
	};

	ABed* m_pBed;
	EState m_eState;
	float m_fAlpha;
	FVector m_vStart;
	FVector m_vEnd;
};

struct FDeath
{
	enum E_STATE
	{
		ES_ROTATE,
		ES_PAUSE,
		ES_DONE,
	};

	E_STATE state;
	float timer;
	float m_fYawStart;
	float m_fYawEnd;
	float m_fAlpha;
};

struct FPostMode
{
	enum E_MODE
	{
		EM_DEFAULT,
		EM_TOMATO,
		EM_BUCKET,
	};

	E_MODE mode;
	bool done;
	float time;
	FVector trgGamma;
	float trgScale;
};

struct FMove
{
	FVector lastLocation;
	float stepDistance;
};

struct FLadder
{
	int32 state;
	ALadder* pLadder;
	float input;
	FVector location;
	FRotator rotation;
	float alpha;
	bool top;
};

struct FPeep
{
	enum E_STATE
	{
		ES_NONE,
		ES_DOWN,
		ES_FORWARD,
		ES_DONE,
		ES_BACK,
		ES_UP,
		ES_EXTREME_UP,
	};

	E_STATE state;
	bool front;
	FVector srcLocation;
	FRotator srcRotation;
	FVector holeLocation;
	FVector upStart;
	ADoor* pDoor;
};

struct FWindow
{
	enum E_STATE
	{
		ES_TO_LINE,
		ES_TO_DOWN,
		ES_TO_CENTER,
		ES_TO_DOWN2,
		ES_LANDING,
	};

	E_STATE state;
	FVector frontDir;
	FVector center;
	float distance;
	FVector srcLocation;
	float floorZ;
	FRotator srcRotation;
	float tmpDistance;
	float alpha;
	AWindow* pWindow;
};
