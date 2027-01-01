#include "HelloNeighborReborn.h"
#include "Gameplay/Human/Human.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Components/AudioComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Landscape.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Framework/GuiElements.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Room.h"
#include "Gameplay/Human/HideHumanComponent.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Flour.h"
#include "Gameplay/Objects/Ladder.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "UMG/Cursor.h"
#include "UMG/GameplayHUD.h"
#include "UMG/Inventory.h"

AHuman* AHuman::m_pThis = nullptr;

// The dev keys: Seven saves the game to Saved/save.dat (on key release); Eight is only tracked (its load is gone)
static bool bSaveKeyDown = false;
static bool bLoadKeyDown = false;

// The name of a hands state (for the log)
static FString HandsStateToString(EHandsState State)
{
	const UEnum* pEnum = FindObject<UEnum>(ANY_PACKAGE, TEXT("EHandsState"), true);
	if (!pEnum)
	{
		return FString("Invalid");
	}
	return pEnum->GetEnumName(State);
}

AHuman::~AHuman()
{
	if (m_pSlip)
	{
		delete m_pSlip;
		m_pSlip = nullptr;
	}
	m_pThis = nullptr;
}

bool AHuman::IsDead()
{
	return m_nHideState == 4 && m_nCaughtState == 2;
}

void AHuman::BeginPlay()
{
	if (!m_pThis)
	{
		m_pThis = this;
	}
	Super::BeginPlay();

	// the Neighbor-near sounds play all the time, at the volume of the fear
	AudioComponent1->SetSound(SosedNearSound1);
	AudioComponent1->Play();
	AudioComponent2->SetSound(SosedNearSound2);
	AudioComponent2->Play();
	AudioComponent3->SetSound(SosedNearSound3);
	AudioComponent3->Play();
	m_pSosed = ASosed::FindSosed();

	PostProcessFearDynamic = UMaterialInstanceDynamic::Create(m_FearParams.PostProcessMaterial, NULL);
	for (TGameObjectIterator<APostProcessVolume> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			It->AddOrUpdateBlendable(PostProcessFearDynamic, 1.0f);
		}
	}
	m_pHUD = Cast<AGameplayHUD>(UGameplayStatics::GetPlayerController(this, 0)->GetHUD());
	m_pHUD->m_pInventory->Hide();
	m_fThrowTime = -1.0f;
	if (m_pSlip)
	{
		delete m_pSlip;
		m_pSlip = nullptr;
	}
	m_fBaseEyeHeight = BaseEyeHeight;
	m_nHideState = 0;
	m_fActionTime = -1.0f;
	Reborn();
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRestoreLevel.AddUObject(this, &AHuman::Reborn);
	}
	m_bFrontBlocked = false;
	// the rooms of the level (ARoom::FindRoom)
	TArray<ARoom*> Rooms;
	for (TGameObjectIterator<ARoom> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			Rooms.AddUnique(*It);
		}
	}
	ARoom::m_Rooms = Rooms;
}

// The components: the Neighbor-near sounds, the hands, the inventory, the camera on the head (a spring arm at Skt_Head),
// the points the Neighbor's scanner looks for
AHuman::AHuman()
	: Home(nullptr)
	, m_fWalkSpeed(460.0f)
	, m_fRunSpeed(805.0f)
	, m_fPowerThrow(800.0f)
	, m_pTrap(nullptr)
{
	m_bGlue = false;
	PrimaryActorTick.bCanEverTick = true;
	m_pSlip = nullptr;
	m_eHandsState = HS_EMPTY;
	m_pMemDragObject = nullptr;
	m_nMemSlot = -1;
	m_nSpeed = 1;
	m_fActionTime = -1.0f;
	GetCapsuleComponent()->SetCollisionProfileName(FName(TEXT("Human")));
	GetCapsuleComponent()->SetCanEverAffectNavigation(false);
	GetMesh()->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);

	AudioComponent1 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent1"));
	AudioComponent1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent2 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent2"));
	AudioComponent2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent3 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent3"));
	AudioComponent3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LeftHandleComponent = CreateDefaultSubobject<ULeftHandleComponent>(TEXT("LeftHandleComponent"));
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
	PassiveDistance = 170.0f;
	ActiveDistance = 220.0f;
	// the camera on the head
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetMesh(), FName(TEXT("Skt_Head")));
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->AttachToComponent(SpringArm, FAttachmentTransformRules::KeepRelativeTransform);
	BodyPointForScanner = CreateDefaultSubobject<USceneComponent>(TEXT("BodyPointForScanner"));
	BodyPointForScanner->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LegsPointForScanner = CreateDefaultSubobject<USceneComponent>(TEXT("LegsPointForScanner"));
	LegsPointForScanner->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

// The hide state (the Neighbor's behaviors check it)
int32 AHuman::GetState()
{
	return m_nHideState;
}

ACupboard* AHuman::GetCupboard()
{
	return m_pCupboard;
}

AFlatActor* AHuman::GetHidePlace()
{
	return m_pHidePlace;
}

void AHuman::SetFear(bool bFear)
{
	m_FearParams.m_bFear = bFear;
}

// The walk speed: a third of it in glue
void AHuman::SetSpeed(uint8 nSpeed)
{
	m_nSpeed = nSpeed;
	if (nSpeed == 1)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fWalkSpeed * 0.33333334f : m_fWalkSpeed;
	}
	else if (nSpeed == 2)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fRunSpeed * 0.33333334f : m_fRunSpeed;
	}
}

// The flour under the player still takes prints
bool AHuman::IsPutFootPrintsFlour() const
{
	return m_pFlour && m_pFlour->m_nMaxPoints > m_pFlour->m_nPoints;
}

// The slip pushes along the view of when it began (Tick); slipping again adds to its time
void AHuman::SetSlipping(float Time, AActor* pCause)
{
	if (m_pSlip)
	{
		m_pSlip->Time += Time;
		m_nHideState = 5;
		return;
	}
	m_pSlip = new FHumanSlip(Time, GetControlRotation().Vector(), pCause);
	m_nHideState = 5;
}

// (the camera component, not a matinee's view)
FVector AHuman::GetCameraLocation()
{
	return Camera->GetComponentLocation();
}

FRotator AHuman::GetCameraRotation()
{
	return Controller->GetControlRotation();
}

// A sight trace from the location to the camera (the player and pIgnore ignored), then the location on the screen
bool AHuman::IsPlayerSee(const FVector& Location, AActor* pIgnore)
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (pIgnore)
	{
		Params.AddIgnoredActor(pIgnore);
	}
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Camera->GetComponentLocation(), ECC_GameTraceChannel4, Params))
	{
		return false;
	}
	APlayerController* pController = Cast<APlayerController>(Controller);
	FVector2D ScreenLocation;
	if (pController->ProjectWorldLocationToScreen(Location, ScreenLocation) && ScreenLocation.X >= 0.0f &&
		ScreenLocation.X < UFlatStatics::ScreenSizeX() && ScreenLocation.Y >= 0.0f && ScreenLocation.Y < UFlatStatics::ScreenSizeY())
	{
		return true;
	}
	return false;
}

float AHuman::CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore, bool bAround)
{
	float fVisibility = 0.0f;
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 5 || m_nHideState == 8 || m_nHideState == 9)
	{
		if (!ALogicVolume::Check(EVolumeType::VT_NoVisible, GetActorLocation()))
		{
			FVector Dir = (Location - GetActorLocation()).GetSafeNormal();
			FVector Side = FVector(0.0f, 0.0f, 1.0f) ^ Dir;
			FVector Points[6];
			Points[0] = GetActorLocation() - Side * GetCapsuleComponent()->GetScaledCapsuleRadius() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
			Points[1] = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
			Points[2] = GetActorLocation() + Side * GetCapsuleComponent()->GetScaledCapsuleRadius() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
			Points[3] = GetActorLocation() - Side * GetCapsuleComponent()->GetScaledCapsuleRadius();
			Points[4] = GetActorLocation();
			Points[5] = GetActorLocation() + Side * GetCapsuleComponent()->GetScaledCapsuleRadius();
			TArray<AActor*> IgnoreActors = Ignore;
			IgnoreActors.Add(this);
			for (int32 i = 0; i < 6; i++)
			{
				bool bVisible;
				if (!bAround)
				{
					bVisible = CalcVisible(GetWorld(), Points[i], Location, Direction, Distance, AngleH, AngleV, IgnoreActors);
				}
				else
				{
					bVisible = CalcVisible(GetWorld(), Points[i], Location, Distance, &IgnoreActors);
				}
				if (bVisible)
				{
					fVisibility += 0.16f;
				}
			}
		}
	}
	return fVisibility;
}

float AHuman::CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore)
{
	return CalcVisibility(Location, Direction, Distance, AngleH, AngleV, Ignore, false);
}

float AHuman::CalcVisibility(const FVector& Location, float Distance, const TArray<AActor*>& Ignore)
{
	return CalcVisibility(Location, FVector::ZeroVector, Distance, 0.0f, 0.0f, Ignore, true);
}

bool AHuman::CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore)
{
	if (FVector::Dist(Point, Eye) < Distance)
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActors(Ignore);
		if (!pWorld->LineTraceSingleByChannel(Hit, Eye, Point, ECC_GameTraceChannel4, Params))
		{
			FVector ToPoint = (Point - Eye).GetSafeNormal();
			FVector Side = (Direction ^ FVector::UpVector).GetSafeNormal();
			float fSide = Side | ToPoint;
			// horizontal: the angle in the ground plane, vertical: the angle in the plane of Direction and up
			float fHorizontal = Direction.X * ToPoint.X + Direction.Y * ToPoint.Y;
			float fVertical = Direction | (ToPoint - Side * fSide);
			if ((AngleH >= 360.0f || fHorizontal > 0.0f) && FMath::Acos(fHorizontal) <= AngleH * 0.5f * PI / 180.0f &&
				(AngleV >= 360.0f || fVertical > 0.0f) && FMath::Acos(fVertical) <= AngleV * 0.5f * PI / 180.0f)
			{
				return true;
			}
		}
	}
	return false;
}

// All around: the distance and the sight trace only
bool AHuman::CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, float Distance, const TArray<AActor*>* pIgnore)
{
	if (FVector::Dist(Point, Eye) < Distance)
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		if (pIgnore)
		{
			Params.AddIgnoredActors(*pIgnore);
		}
		if (!pWorld->LineTraceSingleByChannel(Hit, Eye, Point, ECC_GameTraceChannel4, Params))
		{
			return true;
		}
	}
	return false;
}

// The last initialized player placed in the level (not a blueprint's: their names have _C) (BeginPlay sets it too; the
// destructor clears it)
AHuman* AHuman::FindHuman()
{
	if (!m_pThis)
	{
		for (TGameObjectIterator<AHuman> It; It; ++It)
		{
			if (*It && It->IsActorInitialized() && !It->GetName().Contains("_C"))
			{
				m_pThis = *It;
			}
		}
		// Not in the original: the player the game mode spawned (BP_Human_C_0), before he began play. Actors begin play in
		// the order of the engine's object hash, which follows the order the classes were loaded in; in the shipped game the
		// player comes first, in the editor the Neighbor (and others) can be first and would keep a null player for good,
		// which crashes at the first noise or sighting. Where the original finds him, this does nothing.
		if (!m_pThis)
		{
			for (TGameObjectIterator<AHuman> It; It; ++It)
			{
				if (*It && It->IsActorInitialized())
				{
					m_pThis = *It;
				}
			}
		}
	}
	return m_pThis;
}

void AHuman::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_eHandsState == HS_SWEEP)
	{
		m_fThrowTime += DeltaSeconds;
	}

	// the action input held: the object in front is taken (or, a closed door with a keyhole, looked through)
	if (m_fActionTime >= 0.0f)
	{
		m_fActionTime += DeltaSeconds;
		if (m_fActionTime >= 0.2f)
		{
			m_fActionTime = -1.0f;
			FHitResult Hit;
			if (CastObject(Hit, false))
			{
				AFlatActor* pObject = Cast<AFlatActor>(Hit.GetActor());
				ADoor* pDoor = Cast<ADoor>(pObject);
				// a trap gives what it holds, else itself when it can be taken
				if (pObject)
				{
					ATrap* pTrap = Cast<ATrap>(pObject);
					if (pTrap)
					{
						if (pTrap->m_pGrabObject && pTrap->m_pGrabObject != pTrap)
						{
							pObject = pTrap->m_pGrabObject;
						}
						else if (pTrap->m_eState != 1)
						{
							pObject = NULL;
						}
					}
				}
				if (pObject && pObject->FlatComponent->Type == EFlatType::FT_Physic && pObject->IsTakeable())
				{
					UInventory* pInv = UInventory::GetInventory(this);
					check(pInv);
					// a free slot, and the hands empty or holding an item (that one goes back into its slot)
					if (pInv->GetFreeSlot() != -1 && (m_eHandsState == HS_EMPTY || m_eHandsState == HS_HOLD))
					{
						m_pMemDragObject = pObject;
						// taken from the Neighbor's belt: he notices
						if (pObject->FlatComponent->Mode == EFlatMode::FM_SosedBelt && m_pSosed)
						{
							m_pSosed->GetBehavior()->NotifyEffect(ESosedEffect::SF_LeftObject, pObject);
						}

						// dragged into the empty hands, or changed for the item held
						if (!pInv->GetCurrentItem())
						{
							SetHandsState(HS_START_DRAG);
						}
						else
						{
							SetHandsState(HS_START_CHANGE);
						}
					}
				}
				else if (pDoor && pDoor->GetDoorState() == EDoorState::DS_CLOSE)
				{
					// nothing to take: a closed door is looked through
					PeekDoor(pDoor);
				}
			}
		}
	}

	// caught by a trap: the camera roll shakes
	if (m_nShake == 1)
	{
		// 16 shakes a second (32 pi radians), the amplitude down 30 a second from 8 (MakeTrapped)
		m_fShakePhase += DeltaSeconds * 32.0f * PI;
		m_fShakeAmplitude -= DeltaSeconds * 30.0f;
		if (m_fShakeAmplitude < 0.0f)
		{
			m_fShakeAmplitude = 0.0f;
			m_nShake = 0;
		}
		Camera->SetRelativeRotation(FRotator(0.0f, 0.0f, FMath::Sin(m_fShakePhase) * m_fShakeAmplitude));
	}

	// the fear: the Neighbor near in the player's room (or outside both of them), less at a door of it, at least half
	// while he attacks; shown by the post process, a camera shake and the Neighbor-near sounds
	if (m_pSosed)
	{
		float fFear = 0.0f;
		float fSoundSpeed = 1.0f;
		// the rooms of the Neighbor and of the camera (null: outside the rooms)
		ARoom* pSosedRoom = ARoom::FindRoom(m_pSosed->GetActorLocation());
		ARoom* pRoom = ARoom::FindRoom(Camera->GetComponentLocation());
		if (m_FearParams.m_bFear)
		{
			if (pSosedRoom == pRoom)
			{
				// the same room, or both outside the rooms: full within MinDistance, down to 0.25 at MaxDistance, 0.15 beyond
				const float fDistance = (m_pSosed->GetActorLocation() - GetActorLocation()).Size();
				fFear = 1.0f;
				if (fDistance > m_FearParams.MinDistance)
				{
					if (fDistance > m_FearParams.MaxDistance)
					{
						fFear = 0.15f;
					}
					else
					{
						fFear = 1.0f - (fDistance - m_FearParams.MinDistance) * 0.75f / (m_FearParams.MaxDistance - m_FearParams.MinDistance);
					}
				}
			}
			else if (pRoom && m_FearParams.m_pSosedDoor && pRoom->HasDoor(m_FearParams.m_pSosedDoor))
			{
				// in another room, at a door of the player's room
				fFear = m_FearParams.DoorFear;
			}

			// attacking: at least half, and the sounds follow four times faster
			if (m_pSosed->GetBehavior() && m_pSosed->GetBehavior()->GetMode() == EBehaviorMode::BM_Attack)
			{
				fFear = FMath::Max(fFear, 0.5f);
				fSoundSpeed = 4.0f;
			}
		}

		// the post process fear: 2 a second
		const float fStep = DeltaSeconds * 2.0f;
		if (FMath::Abs(fFear - m_FearParams.m_fFear) > fStep)
		{
			m_FearParams.m_fFear += copysignf(1.0f, fFear - m_FearParams.m_fFear) * fStep;
		}
		else
		{
			m_FearParams.m_fFear = fFear;
		}
		PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Fear")), m_FearParams.m_fFear);

		// the camera shake: to a random rotation (larger with the fear), 180 degrees a second, a new one each 0.03 s
		if (m_FearParams.m_fFear > 0.0f)
		{
			if (m_FearParams.m_fShakeTime >= 0.0f)
			{
				// each axis toward the target, the short way round
				FVector vShake = m_FearParams.m_rShake.Euler();
				FVector vTarget = m_FearParams.m_rShakeTarget.Euler();
				for (int32 i = 0; i < 3; i++)
				{
					const float fDelta = UFlatStatics::DiffAngle(vShake[i], vTarget[i]);
					if (FMath::Abs(fDelta) > DeltaSeconds * 180.0f)
					{
						vShake[i] += copysignf(1.0f, fDelta) * DeltaSeconds * 180.0f;
					}
					else
					{
						vShake[i] = vTarget[i];
					}
				}
				m_FearParams.m_rShake = FRotator::MakeFromEuler(vShake);
				Camera->SetRelativeRotation(m_FearParams.m_rShake);
				// a new target each 0.03 s: pitch and yaw up to 0.35 degrees by the fear cubed
				m_FearParams.m_fShakeTime -= DeltaSeconds;
				if (m_FearParams.m_fShakeTime <= 0.0f)
				{
					m_FearParams.m_fShakeTime = 0.03f;
					const float fAmplitude = FMath::Pow(m_FearParams.m_fFear, 3.0f) * 0.35f;
					m_FearParams.m_rShakeTarget = FRotator(FMath::FRand() * 2.0f - 1.0f, FMath::FRand() * 2.0f - 1.0f, 0.0f).GetNormalized() * fAmplitude;
				}
			}
			else
			{
				// the shake starts from rest
				m_FearParams.m_fShakeTime = 0.0f;
				m_FearParams.m_rShake = FRotator::ZeroRotator;
				Camera->SetRelativeRotation(FRotator::ZeroRotator);
			}
		}
		else if (m_FearParams.m_fShakeTime >= 0.0f)
		{
			// no fear: the shake stops (it starts again from rest)
			m_FearParams.m_fShakeTime = -1.0f;
		}

		// the Neighbor-near sounds: half a second to follow (an eighth while he attacks), one a third of the fear each
		const float fSoundStep = DeltaSeconds * 0.5f * fSoundSpeed;
		if (FMath::Abs(fFear - m_FearParams.m_fSound) > fSoundStep)
		{
			m_FearParams.m_fSound += copysignf(1.0f, fFear - m_FearParams.m_fSound) * fSoundStep;
		}
		else
		{
			m_FearParams.m_fSound = fFear;
		}
		// the first sound over the first third of the fear, the second over the second third, the third over the last
		// (a volume set only when it changes)
		float fVolume = FMath::Clamp(m_FearParams.m_fSound / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent1->VolumeMultiplier)
		{
			AudioComponent1->SetVolumeMultiplier(fVolume);
		}
		fVolume = FMath::Clamp((m_FearParams.m_fSound - 0.33f) / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent2->VolumeMultiplier)
		{
			AudioComponent2->SetVolumeMultiplier(fVolume);
		}
		fVolume = FMath::Clamp((m_FearParams.m_fSound - 0.66f) / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent3->VolumeMultiplier)
		{
			AudioComponent3->SetVolumeMultiplier(fVolume);
		}
	}

	// the view kept on the fixed axes (SetFixRotation)
	// (a cupboard keeps the view within 20 degrees of yaw and 10 of pitch; the scenarios fix it during their scenes)
	FVector vEuler = Controller->GetControlRotation().Euler();
	for (int32 i = 0; i < 3; i++)
	{
		if (m_bFixAxis[i])
		{
			// beyond the angle allowed: back to the edge of it
			const float fDelta = UFlatStatics::DiffAngle(m_vFixRotation[i], vEuler[i]);
			if (FMath::Abs(fDelta) > m_vFixAngle[i])
			{
				vEuler[i] = m_vFixRotation[i] + copysign(1.0, (double)fDelta) * m_vFixAngle[i];
			}
		}
	}
	Controller->SetControlRotation(FRotator::MakeFromEuler(vEuler));

	// the hide states: free (running), climbing through a window, at a keyhole, on a ladder, frightened, trapped, in a
	// cupboard, at a hiding place, caught by the Neighbor, slipping
	if (m_nHideState == 0)
	{
		// running (not crouched): faster, and the eye height and the roll bob with the distance run
		const bool bCrouching = GetMovementComponent()->IsCrouching();
		if (m_bRun && !m_bRunning && !bCrouching)
		{
			// (the eye height when it began kept)
			m_bRunning = true;
			m_fRunEyeHeight = BaseEyeHeight;
			m_fRunPhase = 0.0f;
			SetSpeed(2);
		}
		else if ((!m_bRun || bCrouching) && m_bRunning)
		{
			m_bRun = false;
			m_bRunning = false;
			if (!bCrouching)
			{
				SetSpeed(1);
			}
			BaseEyeHeight = m_fRunEyeHeight;
			FRotator Rotation = Controller->GetControlRotation();
			Rotation.Roll = 0.0f;
			Controller->SetControlRotation(Rotation);
		}
		if (m_bRunning)
		{
			// a radian of phase each 57 run: the eye height 10 up and down, the roll a degree each way at half the pace
			m_fRunPhase += GetVelocity().Size() * DeltaSeconds * (PI / 180.0f);
			BaseEyeHeight = FMath::Sin(m_fRunPhase) * 10.0f + m_fRunEyeHeight;
			FRotator Rotation = Controller->GetControlRotation();
			Rotation.Roll = FMath::Sin(m_fRunPhase * 0.5f);
			Controller->SetControlRotation(Rotation);
		}
	}
	else if (m_nHideState == 9)
	{
		// climbing through a window: to it, down, through, down beyond it (each in a fifth of a second), then landing
		// (WindowClimb set it up: the start, the view, the window center and direction, the floor beyond it)
		if (m_nWindowState == 0)
		{
			// to the window at the player's height (the capsule radius before its center), facing through it
			const FVector vLocation = GetActorLocation();
			const FVector vTarget = m_vWindowCenter + m_vWindowDirection * m_fWindowRadius;
			const FRotator rTarget = (-m_vWindowDirection).Rotation();
			m_fWindowAlpha = FMath::Min(m_fWindowAlpha + DeltaSeconds * 5.0f, 1.0f);
			SetActorLocation(FMath::Lerp(m_vWindowStart, FVector(vTarget.X, vTarget.Y, vLocation.Z), m_fWindowAlpha));
			Controller->SetControlRotation(LerpRotation(m_rWindowRotation, rTarget, m_fWindowAlpha));
			if (m_fWindowAlpha >= 1.0f)
			{
				m_vWindowStart = GetActorLocation();
				m_rWindowRotation = Controller->GetControlRotation();
				m_fWindowAlpha = 0.0f;
				m_nWindowState = 1;
			}
		}
		else if (m_nWindowState == 1)
		{
			// down 15, the view kept
			const FRotator rTarget = m_rWindowRotation;
			const FVector vTarget = m_vWindowStart - FVector(0.0f, 0.0f, 15.0f);
			m_fWindowAlpha = FMath::Min(m_fWindowAlpha + DeltaSeconds * 5.0f, 1.0f);
			SetActorLocation(FMath::Lerp(m_vWindowStart, vTarget, m_fWindowAlpha));
			Controller->SetControlRotation(LerpRotation(m_rWindowRotation, rTarget, m_fWindowAlpha));
			if (m_fWindowAlpha >= 1.0f)
			{
				m_vWindowStart = GetActorLocation();
				m_rWindowRotation = Controller->GetControlRotation();
				m_fWindowAlpha = 0.0f;
				m_nWindowState = 2;
			}
		}
		else if (m_nWindowState == 2)
		{
			// through to its center, looking 15 down
			const FRotator rTarget = m_rWindowRotation - FRotator(15.0f, 0.0f, 0.0f);
			m_fWindowAlpha = FMath::Min(m_fWindowAlpha + DeltaSeconds * 5.0f, 1.0f);
			SetActorLocation(FMath::Lerp(m_vWindowStart, m_vWindowCenter, m_fWindowAlpha));
			Controller->SetControlRotation(LerpRotation(m_rWindowRotation, rTarget, m_fWindowAlpha));
			if (m_fWindowAlpha >= 1.0f)
			{
				m_vWindowStart = GetActorLocation();
				m_rWindowRotation = Controller->GetControlRotation();
				m_fWindowAlpha = 0.0f;
				m_nWindowState = 3;
			}
		}
		else if (m_nWindowState == 3)
		{
			// down beyond it (the capsule radius past its center) onto the floor there, looking up again
			const FRotator rTarget = m_rWindowRotation + FRotator(15.0f, 0.0f, 0.0f);
			// beyond the window, standing on its floor
			FVector vTarget = m_vWindowCenter - m_vWindowDirection * m_fWindowRadius;
			vTarget.Z = GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + m_fWindowFloor;
			m_fWindowAlpha = FMath::Min(m_fWindowAlpha + DeltaSeconds * 5.0f, 1.0f);
			SetActorLocation(FMath::Lerp(m_vWindowStart, vTarget, m_fWindowAlpha));
			Controller->SetControlRotation(LerpRotation(m_rWindowRotation, rTarget, m_fWindowAlpha));
			if (m_fWindowAlpha >= 1.0f)
			{
				m_vWindowStart = GetActorLocation();
				m_nWindowState = 4;
				m_fWindowAlpha = 0.0f;
			}
		}
		else if (m_nWindowState == 4)
		{
			// the landing: a dip of 20
			// (half a sine over a fifth of a second)
			m_fWindowAlpha += PI * 5.0f * DeltaSeconds;
			if (m_fWindowAlpha > PI)
			{
				m_fWindowAlpha = PI;
			}
			SetActorLocation(m_vWindowStart - FVector(0.0f, 0.0f, FMath::Sin(m_fWindowAlpha) * 20.0f));
			if (m_fWindowAlpha >= PI)
			{
				Unhide();
			}
		}
	}
	else if (m_nHideState == 8)
	{
		// looking through a keyhole; the door opened meanwhile: the camera goes back at once
		if (m_nPeekState != 5 && m_pPeekDoor->GetDoorState() == EDoorState::DS_OPEN)
		{
			Unpeek(true);
		}
		if (m_nPeekState == 0)
		{
			// the camera to 50 in front of the keyhole (200 a second), the view through it (90 degrees a second)
			bool bReady = true;
			FVector vLocation = m_pPeekDoor->GetKeyHole()->GetComponentLocation();
			// (the player's side; in the spring arm's space below)
			vLocation += m_pPeekDoor->GetFrontVector() * 50.0f * (m_bPeekFront ? 1.0f : -1.0f);
			const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			const float fStep = DeltaSeconds * 200.0f;
			if ((vLocal - vCamera).Size() > fStep)
			{
				Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
				bReady = false;
			}
			else
			{
				Camera->SetRelativeLocation(vLocal);
				m_vPeekCamera = vCamera;
			}
			// the view through the door (its front vector turned toward the far side)
			const FRotator rTarget = (m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? -1.0f : 1.0f)).Rotation();
			const FVector vTarget = rTarget.Euler();
			FVector vView = Controller->GetControlRotation().Euler();
			const float fAngleStep = DeltaSeconds * 90.0f;
			for (int32 i = 0; i < 3; i++)
			{
				const float fDelta = UFlatStatics::DiffAngle(vView[i], vTarget[i]);
				if (FMath::Abs(fDelta) > fAngleStep)
				{
					bReady = false;
					vView[i] += copysignf(1.0f, fDelta) * fAngleStep;
				}
				else
				{
					vView[i] = vTarget[i];
				}
			}
			Controller->SetControlRotation(FRotator::MakeFromEuler(vView));
			// both there: the cursor hidden, the camera into the keyhole
			if (bReady)
			{
				UCursor::GetInstance()->Hide();
				m_nPeekState = 1;
			}
		}
		else if (m_nPeekState == 1)
		{
			// the camera through the keyhole to 40 beyond the door, the hole closing in; then the player 100 in front of
			// the door and the camera where it got to
			FVector vLocation = m_pPeekDoor->GetKeyHole()->GetComponentLocation();
			// (the far side of the door)
			vLocation += m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? -1.0f : 1.0f) * 40.0f;
			const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			const float fStep = DeltaSeconds * 200.0f;
			if ((vLocal - vCamera).Size() > fStep)
			{
				// the hole closing in as the camera goes
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), (m_vPeekCamera - vCamera).Size() / (m_vPeekCamera - vLocal).Size());
				Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
			}
			else
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 1.0f);
				Camera->SetRelativeLocation(vLocal);
				// the player moved to his side of the door, the camera kept where it is (its new place relative to him:
				// where the hole is full)
				const FVector vWorld = Camera->GetComponentLocation();
				SetActorLocation(m_pPeekDoor->GetActorLocation() + m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? 1.0f : -1.0f) * 100.0f);
				Camera->SetRelativeLocation(SpringArm->GetComponentTransform().Inverse().TransformPosition(vWorld));
				m_vPeekCamera = Camera->GetRelativeTransform().GetLocation();
				m_nPeekState = 2;
			}
		}
		else if (m_nPeekState == 2)
		{
			// looking: the view within 25 degrees (yaw) and 10 (pitch) of through the door
			// (the front vector's rotation, turned round when looking from the front side)
			const FRotator rBase = m_bPeekFront ? FRotator(0.0f, 180.0f, 0.0f) : FRotator::ZeroRotator;
			const FRotator rTarget = m_pPeekDoor->GetFrontVector().Rotation() + rBase;
			FRotator rView = Controller->GetControlRotation();
			float fDelta = UFlatStatics::DiffAngle(rTarget.Yaw, rView.Yaw);
			if (FMath::Abs(fDelta) > 25.0f)
			{
				rView.Yaw = copysignf(1.0f, fDelta) * 25.0f + rTarget.Yaw;
			}
			fDelta = UFlatStatics::DiffAngle(rTarget.Pitch, rView.Pitch);
			if (FMath::Abs(fDelta) > 10.0f)
			{
				rView.Pitch = copysignf(1.0f, fDelta) * 10.0f + rTarget.Pitch;
			}
			Controller->SetControlRotation(rView);
		}
		else if (m_nPeekState == 3)
		{
			// the camera back out to 50 in front of the door, the hole opening
			FVector vLocation = m_pPeekDoor->GetActorLocation();
			// (the player's side)
			vLocation += m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? 1.0f : -1.0f) * 50.0f;
			const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			const float fStep = DeltaSeconds * 200.0f;
			if ((vLocal - vCamera).Size() > fStep)
			{
				// the hole opening as the camera goes
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 1.0f - (m_vPeekCamera - vCamera).Size() / (m_vPeekCamera - vLocal).Size());
				Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
			}
			else
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
				Camera->SetRelativeLocation(vLocal);
				m_vPeekCameraWorld = Camera->GetComponentLocation();
				m_nPeekState = 4;
				UCursor::GetInstance()->Show();
			}
		}
		else if (m_nPeekState == 4 || m_nPeekState == 5)
		{
			// the camera back to its place (200 a second, 500 when the door opened)
			// (to where it was before: m_vPeekCameraLocation)
			const float fStep = DeltaSeconds * (m_nPeekState == 4 ? 200.0f : 500.0f);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			if ((m_vPeekCameraLocation - vCamera).Size() > fStep)
			{
				Camera->SetRelativeLocation(vCamera + (m_vPeekCameraLocation - vCamera).GetSafeNormal() * fStep);
			}
			else
			{
				Camera->SetRelativeLocation(m_vPeekCameraLocation);
				Unhide();
			}
		}
	}
	else if (m_nHideState == 7)
	{
		// on a ladder
		if (m_nLadderState == 0)
		{
			// climbing (100 a second; down only when got on at the top), kept in front of the ladder
			if (m_fLadderInput == 0.0f)
			{
				m_bLadderTop = false;
			}
			else
			{
				// got on at the top: down whatever the input
				const float fClimb = m_bLadderTop ? -1.0f : m_fLadderInput;
				SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, fClimb * 100.0f) * DeltaSeconds);
				if (fClimb >= 0.0f)
				{
					// the feet near the top of the ladder: getting off
					// (within 100 of its top)
					if (GetCapsuleComponent()->Bounds.GetBox().Min.Z > m_pLadder->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 100.0f)
					{
						m_nLadderState = 2;
						m_vLadderLocation = GetActorLocation();
					}
				}
				else
				{
					// a floor below: off the ladder
					FCollisionQueryParams Params;
					Params.AddIgnoredActor(this);
					FHitResult Hit;
					// (within the half height below)
					const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
					if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_PhysicsBody, Params))
					{
						Unhide();
						// got on at the top: the forward input is ignored until released
						if (m_bLadderTop)
						{
							m_bFrontBlocked = true;
						}
					}
				}
				m_fLadderInput = 0.0f;
				// toward the front of the ladder (the capsule radius and 5 out of its center), 10 a second
				const FVector vTarget = FVector(m_pLadder->GetCenter().X, m_pLadder->GetCenter().Y, GetActorLocation().Z) +
					m_pLadder->GetFrontVector() * (GetCapsuleComponent()->GetScaledCapsuleRadius() + 5.0f);
				const float fStep = DeltaSeconds * 10.0f;
				if ((vTarget - GetActorLocation()).Size() > fStep)
				{
					SetActorLocation(GetActorLocation() + (vTarget - GetActorLocation()).GetSafeNormal() * fStep);
				}
			}
		}
		else if (m_nLadderState == 2)
		{
			// at the top: back returns to climbing, forward gets off beyond the ladder
			if (m_fLadderInput != 0.0f)
			{
				// 100 a second
				const float fStep = DeltaSeconds * 100.0f;
				if (m_fLadderInput <= 0.0f)
				{
					// back down to where it got off the climbing
					if ((m_vLadderLocation - GetActorLocation()).Size() <= fStep)
					{
						SetActorLocation(m_vLadderLocation);
						m_nLadderState = 0;
						m_fLadderInput = 0.0f;
						goto Done;
					}
					SetActorLocation(GetActorLocation() + m_pLadder->GetFrontVector() * fStep);
				}
				else
				{
					// forward off the ladder beyond 0.7 of the capsule radius
					if ((m_vLadderLocation - GetActorLocation()).Size() + fStep > GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.7f)
					{
						SetActorLocation(m_vLadderLocation - m_pLadder->GetFrontVector() * (GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.7f + fStep));
						Unhide();
						m_fLadderInput = 0.0f;
						goto Done;
					}
					SetActorLocation(GetActorLocation() - m_pLadder->GetFrontVector() * fStep);
				}
				m_fLadderInput = 0.0f;
			}
		}
		else if (m_nLadderState == 1)
		{
			// getting on at the top: to the front of the ladder, turning to face it (in half a second)
			// (the yaw turned to face the ladder; the actor turns with the view)
			const FRotator rFront = m_pLadder->GetFrontView();
			const FVector vTarget = FVector(m_pLadder->GetCenter().X, m_pLadder->GetCenter().Y, GetActorLocation().Z) +
				m_pLadder->GetFrontVector() * (GetCapsuleComponent()->GetScaledCapsuleRadius() + 10.0f);
			m_fLadderAlpha += DeltaSeconds * 2.0f;
			if (m_fLadderAlpha > 1.0f)
			{
				m_fLadderAlpha = 1.0f;
			}
			SetActorLocation(FMath::Lerp(m_vLadderLocation, vTarget, m_fLadderAlpha));
			Controller->SetControlRotation(FRotator(Controller->GetControlRotation().Pitch, FMath::Lerp(m_rLadderRotation.Yaw, rFront.Yaw, m_fLadderAlpha), Controller->GetControlRotation().Roll));
			SetActorRotation(FRotator(GetActorRotation().Pitch, Controller->GetControlRotation().Yaw, GetActorRotation().Roll));
			if (m_fLadderAlpha >= 1.0f)
			{
				m_nLadderState = 0;
				m_bLadderTop = true;
			}
		}
	}
	else if (m_nHideState == 6)
	{
		// frightened (a spider)
		// (ASpider: 4 seconds)
		m_fHideStateTime -= DeltaSeconds;
		if (m_fHideStateTime <= 0.0f)
		{
			m_nHideState = 0;
		}
	}
	else if (m_nHideState == 1)
	{
		// trapped: the oldest jump forgotten (never: the times are compared the wrong way round)
		if (m_JumpTimes.Num() != 0)
		{
			// (meant: the oldest over 4 seconds ago)
			if (m_JumpTimes[0] - GetWorld()->TimeSeconds >= 4.0f)
			{
				m_JumpTimes.RemoveAt(0);
			}
		}
	}
	else if (m_nHideState == 2)
	{
		// in a cupboard
		if (m_nCupboardState == 0)
		{
			// (once it is open) to the front of it, 500 a second
			if (m_pCupboard->GetDoorState() == EDoorState::DS_OPEN)
			{
				const float fStep = DeltaSeconds * 500.0f;
				if ((GetActorLocation() - m_vCupboardLocation).Size() <= fStep)
				{
					// there: the movement input counted from now
					m_nCupboardState = 1;
					m_vCupboardMove = FVector::ZeroVector;
					SetActorLocation(m_vCupboardLocation);
				}
				else
				{
					SetActorLocation(GetActorLocation() + (m_vCupboardLocation - GetActorLocation()).GetSafeNormal() * fStep);
				}
			}
		}
		else if (m_nCupboardState == 1)
		{
			// turning to face out of it (720 degrees a second); then it closes on the player and the view is kept
			// within 20 degrees (yaw) and 10 (pitch)
			const float fStep = DeltaSeconds * 720.0f;
			FRotator rView = Controller->GetControlRotation();
			// (facing out: the cupboard's yaw and 90)
			const float fYaw = UFlatStatics::DiffAngle(rView.Yaw, m_pCupboard->GetActorRotation().Yaw + 90.0f);
			if (FMath::Abs(fYaw) > fStep)
			{
				rView.Yaw += copysignf(1.0f, fYaw) * fStep;
			}
			const float fPitch = UFlatStatics::DiffAngle(rView.Pitch, 0.0f);
			if (FMath::Abs(fPitch) > fStep)
			{
				rView.Pitch += copysignf(1.0f, fPitch) * fStep;
			}
			if (FMath::Abs(fYaw) <= fStep && FMath::Abs(fPitch) <= fStep)
			{
				m_nCupboardState = 2;
				// in: its doors close on the player
				m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
				Controller->SetControlRotation(FRotator(0.0f, m_pCupboard->GetActorRotation().Yaw + 90.0f, 0.0f));
				// the view kept within 20 degrees of yaw and 10 of pitch until out
				SetFixRotation(true, 2, 20.0f);
				SetFixRotation(true, 1, 10.0f);
			}
			else
			{
				Controller->SetControlRotation(rView);
			}
		}
		else if (m_nCupboardState == 2)
		{
			// in it: the movement input leans the player along its front, within 5 of its front point
			if (m_vCupboardMove != FVector::ZeroVector)
			{
				// (the input's share along the cupboard's front, 5 a second)
				const FVector vForward = m_pCupboard->GetActorRotation().Vector();
				const FVector vMove = m_vCupboardMove.GetSafeNormal();
				const FVector vLocation = GetActorLocation();
				SetActorLocation(GetActorLocation() + vForward * (vForward | vMove) * DeltaSeconds * 5.0f);
				// not 5 from its front point
				if ((GetActorLocation() - m_vCupboardLocation).Size() >= 5.0f)
				{
					SetActorLocation(vLocation);
				}
				m_vCupboardMove = FVector::ZeroVector;
			}
		}
		else if (m_nCupboardState == 3 && m_pCupboard->GetDoorState() == EDoorState::DS_OPEN)
		{
			// (once it is open) out of it, 500 a second; then it closes
			const float fStep = DeltaSeconds * 500.0f;
			if ((GetActorLocation() - m_vCupboardLocation).Size() > fStep)
			{
				SetActorLocation(GetActorLocation() + (m_vCupboardLocation - GetActorLocation()).GetSafeNormal() * fStep);
			}
			else
			{
				// out: its doors closed
				m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
				SetActorLocation(m_vCupboardLocation);
				Unhide();
			}
		}
	}
	else if (m_nHideState == 3)
	{
		// at a hiding place: the pitch turned (180 degrees a second), to its front, under it, and back (each in half
		// a second)
		if (m_fHidePitch != 0.0f)
		{
			// the step signed as what is left to turn
			float fStep = DeltaSeconds * 180.0f;
			if (FMath::Abs(m_fHidePitch) > fStep)
			{
				if (m_fHidePitch > 0.0f)
				{
					m_fHidePitch -= fStep;
				}
				else
				{
					m_fHidePitch += fStep;
				}
				if (m_fHidePitch <= 0.0f)
				{
					fStep = -fStep;
				}
				// (the pitch turned by the step)
				GetPlayerController()->SetControlRotation(GetPlayerController()->GetControlRotation() + FRotator(fStep, 0.0f, 0.0f));
			}
			else
			{
				// the rest of it
				GetPlayerController()->SetControlRotation(GetPlayerController()->GetControlRotation() + FRotator(m_fHidePitch, 0.0f, 0.0f));
				m_fHidePitch = 0.0f;
			}
		}
		// 0: to its front, 1: under it, 2: hidden (until the action input: 3), 3: back to its front, 4: back to the start
		m_fHideTime += DeltaSeconds;
		if (m_nHideStep == 0)
		{
			m_fHideAlpha += DeltaSeconds * 2.0f;
			if (m_fHideAlpha >= 1.0f)
			{
				m_nHideStep = 1;
				m_fHideAlpha = 0.0f;
				SetActorLocation(m_vHideFront);
			}
			else
			{
				SetActorLocation(FMath::Lerp(m_vHideStart, m_vHideFront, m_fHideAlpha));
			}
		}
		else if (m_nHideStep == 1)
		{
			m_fHideAlpha += DeltaSeconds * 2.0f;
			if (m_fHideAlpha < 1.0f)
			{
				SetActorLocation(FMath::Lerp(m_vHideFront, m_vHideUnder, m_fHideAlpha));
			}
			else
			{
				m_nHideStep = 2;
				m_fHideAlpha = 0.0f;
				SetActorLocation(m_vHideUnder);
			}
		}
		else if (m_nHideStep == 3)
		{
			m_fHideAlpha += DeltaSeconds * 2.0f;
			if (m_fHideAlpha < 1.0f)
			{
				SetActorLocation(FMath::Lerp(m_vHideUnder, m_vHideFront, m_fHideAlpha));
			}
			else
			{
				m_nHideStep = 4;
				m_fHideAlpha = 0.0f;
				SetActorLocation(m_vHideFront);
			}
		}
		else if (m_nHideStep == 4)
		{
			m_fHideAlpha += DeltaSeconds * 2.0f;
			if (m_fHideAlpha < 1.0f)
			{
				SetActorLocation(FMath::Lerp(m_vHideFront, m_vHideStart, m_fHideAlpha));
			}
			else
			{
				Unhide();
				m_fHideAlpha = 0.0f;
				SetActorLocation(m_vHideStart);
			}
		}
	}
	else if (m_nHideState == 4)
	{
		// caught by the Neighbor: the view's yaw turns to his eyes (500 degrees a second), then it plays out for 0.65 s
		if (m_nCaughtState == 0)
		{
			m_fCaughtAlpha += DeltaSeconds * 500.0f / FMath::Abs(m_fCaughtYawFrom - m_fCaughtYawTo);
			if (m_fCaughtAlpha >= 1.0f)
			{
				m_fCaughtAlpha = 1.0f;
				m_nCaughtState = 1;
			}
			FRotator rView = Controller->GetControlRotation();
			rView.Yaw = (m_fCaughtYawTo - m_fCaughtYawFrom) * m_fCaughtAlpha + m_fCaughtYawFrom;
			Controller->SetControlRotation(rView);
		}
		else if (m_nCaughtState == 1)
		{
			// (then IsDead: the game mode restores the level)
			m_fCaughtTime += DeltaSeconds;
			if (m_fCaughtTime > 0.65f)
			{
				m_nCaughtState = 2;
			}
		}
	}
	else if (m_nHideState == 5)
	{
		// slipping (a banana): pushed along the view of when it began
		// (SetSlipping; sidestepping ends it: InputMoveRight)
		m_pSlip->Elapsed += DeltaSeconds;
		if (m_pSlip->Time > m_pSlip->Elapsed)
		{
			// (the slip's direction, full input)
			AddMovementInput(m_pSlip->Direction);
		}
		else
		{
			// over
			delete m_pSlip;
			m_pSlip = nullptr;
			m_nHideState = 0;
		}
	}
Done:

	// a screen effect set (a bucket of water, a tomato): applied once (the effect itself is not shown)
	// (ADoor, ATomato set it)
	if (!m_bEffectStarted)
	{
		m_bEffectStarted = true;
	}

	// the steps: a sound each 200 walked (not on the landscape) that the Neighbor hears
	if (GetVelocity().Size() > 0.0f)
	{
		// (the distance walked on the ground plane)
		m_fStepDistance += (GetActorLocation() - m_vStepLocation).Size2D();
		m_vStepLocation = GetActorLocation();
		if (m_fStepDistance > 200.0f)
		{
			m_fStepDistance = 0.0f;
			// running, crouching or walking
			const FSound* pSound = m_bRunning ? &RunStepSound : (GetMovementComponent()->IsCrouching() ? &CrouchStepSound : &WalkStepSound);
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			// the floor below (to 1.1 the half height), not the landscape
			const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.1f);
			if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_WorldStatic, Params) && Hit.GetActor() &&
				!Hit.GetActor()->GetClass()->IsChildOf<ALandscape>())
			{
				UGameplayStatics::PlaySound2D(GetWorld(), pSound->Sound);
				// the Neighbor hears it where the player is
				UFlatStatics::PlaySound(GetWorld(), *pSound, NULL, false, FVector::ZeroVector, true, GetActorLocation());
			}
		}
	}

	// the dev keys
	// (Seven saves on release; Eight is only tracked: its load is gone)
	if (Cast<APlayerController>(GetController())->IsInputKeyDown(EKeys::Seven))
	{
		bSaveKeyDown = true;
	}
	else if (bSaveKeyDown)
	{
		bSaveKeyDown = false;
		// (the game mode writes it)
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString(TEXT("SavedTo: ")) + FPaths::GameSavedDir() + TEXT("save.dat"));
		const FString Path = FPaths::GameSavedDir() + TEXT("save.dat");
		Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->Save(Path);
	}
	if (Cast<APlayerController>(GetController())->IsInputKeyDown(EKeys::Eight))
	{
		bLoadKeyDown = true;
	}
	else if (bLoadKeyDown)
	{
		// (its load into the game mode, restarting the level, is gone)
		bLoadKeyDown = false;
	}

	// the cursor: an object that can be used or taken in front
	// (1: something to use or to take)
	bool bCursor = false;
	FHitResult Hit;
	if (CastObject(Hit, true))
	{
		AActor* pActor = Hit.GetActor();
		if (pActor && pActor->IsA<AFlatActor>())
		{
			if (Cast<UActionComponent>(pActor->FindComponentByClass(UActionComponent::StaticClass())))
			{
				bCursor = true;
			}
			else
			{
				bCursor = ((AFlatActor*)pActor)->FlatComponent->Type == EFlatType::FT_Physic;
			}
		}
	}
	// (the crosshair widget registers itself: UCursor::SetThis)
	UCursor* pCursor = UCursor::GetInstance();
	check(pCursor);
	pCursor->SetCursor(bCursor);
}

// Hides the player at a place (a table, a bed, a bath: ATable, ABed, ABath with its UHideHumanComponent): the player
// goes to its front, then under it (where the component puts his body, the eyes at EyesDelta), the movement off;
// the pitch turns to the place's TargetPitch; the Neighbor learns where the player hid
void AHuman::Hide(AFlatActor* pPlace)
{
	m_nHideState = 3;
	m_pHidePlace = pPlace;
	m_vHideStart = GetActorLocation();
	m_fHideAlpha = 0.0f;
	// in front of it first (at the player's height), unless down first (in front at its height)
	if (!pPlace->GetHideHumanComponent()->bDownFirst)
	{
		m_vHideFront = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation() + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
		// (at the player's height)
		m_vHideFront.Z = m_vHideStart.Z;
	}
	else
	{
		m_vHideFront = m_vHideStart + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
		// (at its height)
		m_vHideFront.Z = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation().Z + m_pHidePlace->GetHideHumanComponent()->EyesDelta.Z;
	}
	// under it: the body place and the eyes
	m_vHideUnder = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation() + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
	// the pitch to turn to
	if (m_pHidePlace->GetHideHumanComponent()->TargetPitch == 0.0f)
	{
		m_fHidePitch = 0.0f;
	}
	else
	{
		m_fHidePitch = UFlatStatics::DiffAngle(Cast<APlayerController>(Controller)->GetControlRotation().Pitch, m_pHidePlace->GetHideHumanComponent()->TargetPitch);
	}
	// the steps from the start (Tick)
	m_fHideTime = 0.0f;
	m_nHideStep = 0;
	GetCharacterMovement()->Deactivate();
	// the Neighbor knows (what he saw of it)
	if (m_pSosed)
	{
		m_pSosed->NotifyHide(pPlace);
	}
}

// Hides the player in a cupboard (ACupboard: used from its front): once it is open the player goes in front of it and
// turns to face out, then stands in it (Tick); the movement off; the Neighbor learns where the player hid
void AHuman::CupboardHide(ACupboard* pCupboard)
{
	m_nHideState = 2;
	m_pCupboard = pCupboard;
	m_nCupboardState = 0;
	// 3 in front of it, at the player's height
	m_vCupboardLocation = m_pCupboard->GetActorLocation() + (m_pCupboard->GetActorRotation() - FRotator(0.0f, 90.0f, 0.0f)).Vector() * 3.0f;
	m_vCupboardLocation.Z = GetActorLocation().Z;
	// the movement off until Unhide
	GetCharacterMovement()->Deactivate();
	// the Neighbor knows
	if (m_pSosed)
	{
		m_pSosed->NotifyHide(pCupboard);
	}
}

// Caught by the Neighbor (his behaviors, ASosed): not while caught, slipping, frightened or climbing; the view turns
// to Location (his eyes), the die sound plays, the movement stops; Tick plays it out (then IsDead)
void AHuman::Die(const FVector& Location)
{
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 2 || m_nHideState == 3 || m_nHideState == 8 || m_nHideState == 9)
	{
		// at a keyhole: the camera back first
		if (m_nHideState == 8)
		{
			// the camera back from the keyhole
			Camera->SetRelativeLocation(m_vPeekCameraLocation);
			PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
		}
		// caught
		m_nHideState = 4;
		// the yaw from here to his eyes, in 0..360
		m_fCaughtYawFrom = GetActorRotation().Yaw;
		const float fYawTo = (Location - Camera->GetComponentLocation()).GetSafeNormal().ToOrientationRotator().Yaw;
		m_fCaughtAlpha = 0.0f;
		m_nCaughtState = 0;
		m_fCaughtYawTo = fYawTo;
		if (m_fCaughtYawFrom < 0.0f)
		{
			m_fCaughtYawFrom += 360.0f;
		}
		if (fYawTo < 0.0f)
		{
			m_fCaughtYawTo = fYawTo + 360.0f;
		}
		// (2D: at the player)
		UGameplayStatics::PlaySound2D(GetWorld(), DieSound);
		GetCharacterMovement()->Deactivate();
	}
}

// Caught by a trap (ATrap::SetGrabObject): held (hide state 1) until four jumps within four seconds (InputJump); the
// camera roll shakes; the InTrap event (the blueprint)
void AHuman::MakeTrapped(ATrap* pTrap)
{
	m_pTrap = pTrap;
	m_nHideState = 1;
	m_nShake = 1;
	m_fShakePhase = 0.0f;
	m_fShakeAmplitude = 8.0f;
	// (kept, never read)
	m_rTrapRotation = Controller->GetControlRotation();
	InTrap();
}

// Starts looking through the keyhole of a closed door (Tick: the action input held on it): from the player's side,
// the camera's place and the view kept for after; the movement off
void AHuman::PeekDoor(ADoor* pDoor)
{
	m_pPeekDoor = pDoor;
	m_nPeekState = 0;
	// the camera's place and the view, for after
	m_vPeekCameraLocation = Camera->GetRelativeTransform().GetLocation();
	m_rPeekRotation = Controller->GetControlRotation();
	// the player's side of the door
	m_bPeekFront = m_pPeekDoor->CheckFront(GetActorLocation());
	GetCharacterMovement()->Deactivate();
	// (Tick: hide state 8)
	m_nHideState = 8;
}

// (null when not a player controller)
APlayerController* AHuman::GetPlayerController()
{
	return Cast<APlayerController>(Controller);
}

// The first hit along the view within ActiveDistance (the player, the Neighbor and the item in the hands ignored) that
// stops it: liquid water and physics volumes let it through
bool AHuman::CastObject(FHitResult& OutHit, bool bHeld)
{
	// the view of the camera manager
	const FVector vDirection = Cast<APlayerController>(Controller)->PlayerCameraManager->GetCameraRotation().Vector();
	const FVector vStart = Cast<APlayerController>(Controller)->PlayerCameraManager->GetCameraLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (m_pSosed)
	{
		Params.AddIgnoredActor(m_pSosed);
	}
	// the item in the hands
	AFlatActor* pItem = UInventory::GetInventory(this)->GetCurrentItem();
	if (pItem)
	{
		Params.AddIgnoredActor(pItem);
	}
	const FVector vEnd = vStart + vDirection * ActiveDistance;
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByChannel(Hits, vStart, vEnd, ECC_PhysicsBody, Params);
	// the first hit that stops the view: what it is decides
	for (int32 i = 0; i < Hits.Num(); i++)
	{
		// (liquid water and physics volumes skipped)
		if (!Hits[i].GetActor() || (Hits[i].GetActor() &&
			!((Hits[i].GetActor()->GetClass()->IsChildOf<AWater>() && Cast<AWater>(Hits[i].GetActor())->Mode != EWaterMode::WM_Ice) ||
			Hits[i].GetActor()->GetClass()->IsChildOf<APhysicsVolume>())))
		{
			if (Hits[i].GetActor() && Hits[i].GetActor()->GetClass()->IsChildOf<AFlatActor>())
			{
				// a held object only when asked for
				if (!bHeld && Cast<AFlatActor>(Hits[i].GetActor())->FlatComponent->Mode == EFlatMode::FM_Hold)
				{
					return false;
				}
				// an object: it
				OutHit = Hits[i];
				return true;
			}
			// not an object: nothing
			return false;
		}
	}
	return false;
}

// Climbs through a window: through the nearest broken glass part the view reaches (within PassiveDistance)
// (each broken glass part made solid for the trace a moment; the climb itself: Tick, hide state 9)
void AHuman::WindowClimb(AWindow* pWindow)
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	int32 nIndex = -1;
	float fMinDistance = 0.0f;
	// the nearest to the player of the broken parts the view reaches
	for (int32 i = 0; i < pWindow->GetGlassesCount(); i++)
	{
		if (pWindow->GetCrashed(i))
		{
			// (a broken part has no collision)
			pWindow->GetGlass(i)->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			const FVector vEnd = Camera->GetComponentLocation() + Controller->GetControlRotation().Vector() * PassiveDistance;
			if (pWindow->GetGlass(i)->LineTraceComponent(Hit, Camera->GetComponentLocation(), vEnd, Params))
			{
				// the distance to its center
				const float fDistance = (pWindow->GetGlass(i)->Bounds.GetBox().GetCenter() - GetActorLocation()).Size();
				if (nIndex < 0 || fDistance < fMinDistance)
				{
					fMinDistance = fDistance;
					nIndex = i;
				}
			}
			pWindow->GetGlass(i)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
	}
	// none: nothing (InputJump then jumps)
	if (nIndex >= 0)
	{
		// the direction through the window towards the player
		m_vWindowDirection = (pWindow->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector();
		if (((GetActorLocation() - pWindow->GetCenter()).GetSafeNormal() | m_vWindowDirection) < 0.0f)
		{
			m_vWindowDirection = -m_vWindowDirection;
		}
		// the center of the glass part, 10 toward the player
		m_vWindowCenter = pWindow->GetGlass(nIndex)->Bounds.GetBox().GetCenter() + m_vWindowDirection * 10.0f;
		m_nHideState = 9;
		m_nWindowState = 0;
		m_pWindow = pWindow;
		// (the player stays the capsule radius from the center)
		m_fWindowRadius = GetCapsuleComponent()->GetScaledCapsuleRadius();
		// the floor beyond the window
		const FVector vStart = m_vWindowCenter - m_vWindowDirection * 100.0f;
		FHitResult FloorHit;
		const bool bFloor = GetWorld()->LineTraceSingleByChannel(FloorHit, vStart, vStart - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody);
		// (none within 500: the window's height)
		const FVector vFloor = bFloor ? FloorHit.ImpactPoint : vStart;
		m_fWindowFloor = vFloor.Z;
		// the first step from here and this view
		m_vWindowStart = GetActorLocation();
		m_rWindowRotation = Controller->GetControlRotation();
		m_fWindowAlpha = 0.0f;
		// (from the start just set: always 0, never read)
		m_fWindowDistance = (GetActorLocation() - m_vWindowStart).Size();
		// the movement off until Unhide
		GetCharacterMovement()->Deactivate();
	}
}

// The forward and back inputs: free, the movement along the view (not forward until released after leaving a ladder
// at the bottom from the top), and a ladder ahead is got on; in a cupboard they lean the player; on a ladder they
// climb
void AHuman::InputMoveFront(float Value)
{
	if (m_nHideState == 0)
	{
		if (!m_bFrontBlocked || Value < 0.0f)
		{
			// (forced: also while the movement is off)
			AddMovementInput(GetControlRotation().Vector(), Value, true);
			if (Value > 0.0f)
			{
				// a ladder: climbed from below when looking at it in front of it (20 degrees), got on at the top from
				// behind it looking away from it
				// (overlapping the capsule 5 wider)
				const FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius() + 5.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(this);
				// (the ladders' collision channel)
				TArray<FOverlapResult> Overlaps;
				if (GetWorld()->OverlapMultiByChannel(Overlaps, GetActorLocation(), FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, Shape, Params) && Overlaps.Num() > 0)
				{
					for (int32 i = 0; i < Overlaps.Num(); i++)
					{
						if (Overlaps[i].GetActor())
						{
							ALadder* pLadder = Cast<ALadder>(Overlaps[i].GetActor());
							if (pLadder)
							{
								// behind it at the top: looking away from it (within 45 degrees)
								if (!pLadder->CheckEnterFront(GetActorLocation()))
								{
									if (pLadder->CheckEnterBack(GetActorLocation()))
									{
										FVector vView = Controller->GetControlRotation().Vector();
										vView.Z = 0.0f;
										vView.Normalize();
										if ((vView | pLadder->GetFrontVector()) > 0.7f)
										{
											// got on at the top: turning to face it (Tick, ladder state 1)
											m_pLadder = pLadder;
											m_fLadderInput = 0.0f;
											m_nLadderState = 1;
											m_rLadderRotation = Controller->GetControlRotation();
											m_fLadderAlpha = 0.0f;
											m_vLadderLocation = GetActorLocation();
											GetCharacterMovement()->Deactivate();
											m_nHideState = 7;
											break;
										}
									}
								}
								else
								{
									// in front of it: looking at it (within 20 degrees)
									FVector vView = Controller->GetControlRotation().Vector();
									vView.Z = 0.0f;
									vView.Normalize();
									if (FMath::Acos(-pLadder->GetFrontVector() | vView) < 20.0f * PI / 180.0f)
									{
										// climbing from below (Tick, ladder state 0)
										m_pLadder = pLadder;
										m_fLadderInput = 0.0f;
										m_nLadderState = 0;
										m_bLadderTop = false;
										GetCharacterMovement()->Deactivate();
										m_nHideState = 7;
										break;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	else if (m_nHideState == 2)
	{
		if (m_nCupboardState == 2)
		{
			// (counted in Tick)
			m_vCupboardMove += GetControlRotation().Vector() * Value;
		}
	}
	else if (m_nHideState == 7 && Value != 0.0f)
	{
		// (up over 0)
		m_fLadderInput = Value;
	}
}

// The right and left inputs: free, the movement across the view; in a cupboard they lean the player; slipping, they
// end the slip
void AHuman::InputMoveRight(float Value)
{
	if (m_nHideState == 0)
	{
		// (forced: also while the movement is off)
		AddMovementInput((GetControlRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector(), Value, true);
	}
	else if (m_nHideState == 2)
	{
		if (m_nCupboardState == 2)
		{
			m_vCupboardMove += (GetControlRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector() * Value;
		}
	}
	else if (m_nHideState == 5 && FMath::Abs(Value) > 0.0f)
	{
		// sidestepping ends the slip: the banana is gone
		m_pSlip->pCause->Destroy();
		delete m_pSlip;
		m_pSlip = nullptr;
		m_nHideState = 0;
		EventSlippingOnBanana();
	}
}

// The forward input released: forward works again (after leaving a ladder at the bottom from the top)
// (bound to InputFront)
void AHuman::InputFrontOff()
{
	m_bFrontBlocked = false;
}

// The action input pressed: its hold time starts (Tick: held 0.2 s, the object in front is taken), and the scenes
// listening (OnActionPressed) get it
void AHuman::InputActionOn()
{
	m_fActionTime = 0.0f;
	bool bTaken = false;
	OnActionPressed.Broadcast(bTaken);
}

// A slot input (InputSlot1..4) or a change of the item in the hands: with the hands empty or holding, its item is
// taken into the hands (HS_START_CHANGE; the item held goes back into its slot), the selected slot again puts it
// away (UInventory::SelectSlot)
void AHuman::SelectSlot(int32 Slot)
{
	if (m_eHandsState == HS_EMPTY || m_eHandsState == HS_HOLD)
	{
		UInventory* pInv = UInventory::GetInventory(this);
		check(pInv);
		if (Slot == pInv->m_nSelected)
		{
			pInv->SelectSlot(Slot);
			return;
		}
		if (pInv->GetItem(Slot))
		{
			m_nMemSlot = Slot;
			SetHandsState(HS_START_CHANGE);
		}
	}
}

void AHuman::SetupPlayerInputComponent(UInputComponent* InputComponent)
{
	Super::SetupPlayerInputComponent(InputComponent);
	InputComponent->BindAxis("InputTurnX", this, &AHuman::InputTurnX);
	InputComponent->BindAxis("InputTurnY", this, &AHuman::InputTurnY);
	InputComponent->BindAxis("InputMoveFront", this, &AHuman::InputMoveFront);
	InputComponent->BindAxis("InputMoveBack", this, &AHuman::InputMoveFront);
	InputComponent->BindAxis("InputMoveRight", this, &AHuman::InputMoveRight);
	InputComponent->BindAxis("InputMoveLeft", this, &AHuman::InputMoveRight);
	InputComponent->BindAction("InputFront", IE_Released, this, &AHuman::InputFrontOff);
	InputComponent->BindAction("InputAction", IE_Pressed, this, &AHuman::InputActionOn);
	InputComponent->BindAction("InputAction", IE_Released, this, &AHuman::InputActionOff);
	InputComponent->BindAction("InputDrop", IE_Pressed, this, &AHuman::InputDropOn);
	InputComponent->BindAction("InputDrop", IE_Released, this, &AHuman::InputDropOff);
	InputComponent->BindAction("InputApply", IE_Pressed, this, &AHuman::InputApplyOn);
	InputComponent->BindAction("InputApply", IE_Released, this, &AHuman::InputApplyOff);
	InputComponent->BindAction("InputJump", IE_Pressed, this, &AHuman::InputJump);
	InputComponent->BindAction("InputRun", IE_Pressed, this, &AHuman::InputRunOn);
	InputComponent->BindAction("InputRun", IE_Released, this, &AHuman::InputRunOff);
	InputComponent->BindAction("InputCrouch", IE_Pressed, this, &AHuman::InputCrouch);
	InputComponent->BindAction("InputSlot1", IE_Pressed, this, &AHuman::InputSlot1);
	InputComponent->BindAction("InputSlot2", IE_Pressed, this, &AHuman::InputSlot2);
	InputComponent->BindAction("InputSlot3", IE_Pressed, this, &AHuman::InputSlot3);
	InputComponent->BindAction("InputSlot4", IE_Pressed, this, &AHuman::InputSlot4);
}

void AHuman::InputActionOff()
{
	bool bTaken = false;
	OnActionReleased.Broadcast(bTaken);
	if (m_nHideState == 2)
	{
		// 150 in front of the cupboard
		m_pCupboard->SetDoorState(EDoorState::DS_OPENING);
		m_nCupboardState = 3;
		m_vCupboardLocation = m_pCupboard->GetActorLocation() + (m_pCupboard->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector() * 150.0f;
		m_vCupboardLocation.Z = GetActorLocation().Z;
	}
	else if (m_nHideState == 8)
	{
		Unpeek(false);
	}
	else
	{
		FHitResult Hit;
		if (CastObject(Hit, false))
		{
			AFlatActor* pObject = Cast<AFlatActor>(Hit.GetActor());
			AMantrap* pMantrap = Cast<AMantrap>(pObject);
			ABed* pBed = Cast<ABed>(pObject);
			ADoor* pDoor = Cast<ADoor>(pObject);
			if (m_nHideState == 3)
			{
				if (m_nHideStep == 2)
				{
					m_nHideStep = 3;
					m_fHideAlpha = 0.0f;
					m_fHidePitch = UFlatStatics::DiffAngle(GetPlayerController()->GetControlRotation().Pitch, 0.0f);
				}
			}
			else if (!pBed || !pBed->bPlayerBed)
			{
				if (m_fActionTime >= 0.0f && m_fActionTime <= 0.2f)
				{
					UActionComponent* pAction = pObject->GetActionComponent();
					if (pAction)
					{
						pAction->MakeAction(this, Hit.GetComponent());
						pObject->OnActionComponent();
					}
				}
			}
			else
			{
				Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->RestoreLevel();
			}
		}
	}
	m_fActionTime = -1.0f;
}

// Stops looking through a keyhole. The door opened: straight back; else from where the camera has got to
void AHuman::Unpeek(bool bInstant)
{
	if (m_nHideState == 8)
	{
		if (!bInstant)
		{
			if (m_nPeekState == 2 || m_nPeekState == 1)
			{
				m_nPeekState = 3;
			}
			else if (m_nPeekState == 0)
			{
				m_nPeekState = 4;
			}
		}
		else if (m_nPeekState != 5)
		{
			m_nPeekState = 5;
			m_vPeekCameraWorld = Camera->GetComponentLocation();
			PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
			UCursor::GetInstance()->Show();
		}
	}
}

// The jump input: trapped, 4 jumps in 4 s free the player; in glue, nothing; crouched, up out of it; else a window
// ahead, or a jump
void AHuman::InputJump()
{
	if (m_nHideState == 1)
	{
		m_JumpTimes.Add(GetWorld()->TimeSeconds);
		if (m_JumpTimes.Num() > 15)
		{
			m_JumpTimes.RemoveAt(0);
		}
		if (m_JumpTimes.Num() > 3)
		{
			for (int32 i = 0; i < m_JumpTimes.Num() - 4; i++)
			{
				if (m_JumpTimes[i + 3] - m_JumpTimes[i] <= 4.0f)
				{
					m_JumpTimes.SetNum(0);
					m_pTrap = nullptr;
					m_nHideState = 0;
					SetSpeed(1);
					OutTrap();
					return;
				}
			}
		}
	}
	else if (m_bGlue)
	{
	}
	else if (GetMovementComponent()->IsCrouching())
	{
		if (GetCharacterMovement()->MovementMode == MOVE_Walking)
		{
			GetCharacterMovement()->AddImpulse(FVector(0.0f, 0.0f, 50000.0f), false);
			GetCharacterMovement()->SetMovementMode(MOVE_Falling);
		}
	}
	else if (m_nHideState == 0)
	{
		if (!GetCharacterMovement()->IsFalling())
		{
			const FCollisionShape Shape = FCollisionShape::MakeBox(FVector(100.0f, 200.0f, 100.0f));
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			TArray<FOverlapResult> Overlaps;
			if (GetWorld()->OverlapMultiByChannel(Overlaps, Camera->GetComponentLocation() + Controller->GetControlRotation().Vector() * 50.0f, Controller->GetControlRotation().Quaternion(), ECC_GameTraceChannel2, Shape, Params) && Overlaps.Num() > 0)
			{
				for (int32 i = 0; i < Overlaps.Num(); i++)
				{
					if (Overlaps[i].GetActor())
					{
						AWindow* pWindow = Cast<AWindow>(Overlaps[i].GetActor());
						if (pWindow)
						{
							WindowClimb(pWindow);
							break;
						}
					}
				}
			}
		}
		if (m_nHideState == 0)
		{
			Jump();
		}
	}
}

void AHuman::InputTurnX(float Value)
{
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 2 || m_nHideState == 3 || m_nHideState == 7 ||
		(m_nHideState == 8 && m_nPeekState == 2))
	{
		AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		check(pGameMode);
		Cast<APlayerController>(Controller)->AddYawInput(Value * pGameMode->GetSensivityMouse());
	}
}

// The view up and down: the game mode's mouse sensitivity, inverted when set; as for the turn, only while free,
// trapped, in a cupboard (its view limits: SetFixRotation), hidden, on a ladder or looking through a keyhole
void AHuman::InputTurnY(float Value)
{
	// (as for the turn)
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 2 || m_nHideState == 3 || m_nHideState == 7 ||
		(m_nHideState == 8 && m_nPeekState == 2))
	{
		// (the game mode's mouse settings)
		AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		check(pGameMode);
		Value *= pGameMode->GetSensivityMouse();
		if (pGameMode->IsInvertMouseY()) Value = -Value;
		Cast<APlayerController>(Controller)->AddPitchInput(Value);
	}
}

void AHuman::InputApplyOn()
{
	UInventory* pInv = UInventory::GetInventory(this);
	check(pInv);
	// the item in the hands used on what is in front (HS_APPLY takes it out of the inventory when that worked), else
	// switched on or off
	if (pInv->GetCurrentItem())
	{
		AFlatActor* pItem = pInv->GetCurrentItem();
		// (used: done)
		bool bApplied = false;
		// an item to use on something
		if (pItem->GetApplyComponent())
		{
			// what is in front, held objects too
			FHitResult Hit;
			CastObject(Hit, true);
			// (an object or nothing)
			AFlatActor* pTarget = Cast<AFlatActor>(Hit.GetActor());
			// its apply component decides
			if (pItem->GetApplyComponent()->MakeApply(this, pTarget, Hit.GetComponent()))
			{
				SetHandsState(HS_APPLY);
				bApplied = true;
			}
			pItem->OnActionApply(Hit.GetActor());
			if (bApplied)
			{
				return;
			}
		}
		if (pItem->GetInteractiveComponent())
		{
			pItem->GetInteractiveComponent()->SetIsInteract(this, pItem->GetInteractiveComponent()->Type == EInteractiveType::IT_PressOnly ? true : !pItem->GetInteractiveComponent()->bInteract);
		}
	}
}

// The apply input released: an item used only while pressed stops
void AHuman::InputApplyOff()
{
	UInventory* pInv = UInventory::GetInventory(this);
	check(pInv);
	AFlatActor* pItem = pInv->GetCurrentItem();
	if (pItem)
	{
		if (pItem->GetInteractiveComponent() && pItem->GetInteractiveComponent()->Type == EInteractiveType::IT_PressOnly)
		{
			pItem->GetInteractiveComponent()->SetIsInteract(this, false);
		}
	}
}

// The drop input pressed with an item in the hands: the throw charges (HS_SWEEP: Tick counts the time held); released
// (InputDropOff) it is thrown or put down
void AHuman::InputDropOn()
{
	if (m_eHandsState == HS_HOLD)
	{
		m_fThrowTime = 0.0f;
		SetHandsState(HS_SWEEP);
	}
}

// (HS_START_THROW: the blueprint plays it, then HS_THROW)
void AHuman::InputDropOff()
{
	if (m_eHandsState == HS_SWEEP)
	{
		SetHandsState(HS_START_THROW);
	}
}

// The run input: held, the player runs (Tick: not crouched); pressed, he stands up first
// (bound pressed and released)
void AHuman::InputRunOn()
{
	if (GetMovementComponent()->IsCrouching())
	{
		UnCrouch(false);
	}
	m_bRun = true;
}

void AHuman::InputRunOff()
{
	m_bRun = false;
}

// The crouch input: crouches or stands up, only while free
// (the character's crouch)
void AHuman::InputCrouch()
{
	if (m_nHideState != 0)
	{
		return;
	}
	if (!GetMovementComponent()->IsCrouching())
	{
		Crouch(false);
	}
	else
	{
		UnCrouch(false);
	}
}

// The slot inputs: the item of a slot into the hands (SelectSlot)
void AHuman::InputSlot1()
{
	SelectSlot(0);
}

void AHuman::InputSlot2()
{
	SelectSlot(1);
}

void AHuman::InputSlot3()
{
	SelectSlot(2);
}

void AHuman::InputSlot4()
{
	SelectSlot(3);
}

// Back as at the level start (BeginPlay, each level restore: AHelloNeighborRebornGameMode::OnRestoreLevel, the
// scenarios): at the player start, walking, no fear (the post process and the sounds), not hiding, the view his,
// at rest; then the RefreshGameData event (the blueprint)
void AHuman::Reborn()
{
	SetSpeed(1);
	// out of a trap
	if (m_pTrap)
	{
		m_pTrap->SetGrabObject(nullptr);
		m_pTrap = nullptr;
		Jump();
	}
	// at the player start
	for (TGameObjectIterator<APlayerStart> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			SetActorLocation(It->GetActorLocation());
			SetActorRotation(It->GetActorRotation());
			Controller->SetControlRotation(It->GetActorRotation());
			break;
		}
	}
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Fear")), 0.0f);
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
	AudioComponent1->SetVolumeMultiplier(0.0f);
	AudioComponent2->SetVolumeMultiplier(0.0f);
	AudioComponent3->SetVolumeMultiplier(0.0f);
	Unhide();
	Cast<APlayerController>(Controller)->SetViewTarget(this);
	m_nShake = 0;
	m_bRun = false;
	m_bRunning = false;
	m_bEffectStarted = true;
	m_nEffect = 0;
	GetCapsuleComponent()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
	m_fStepDistance = 0.0f;
	m_vStepLocation = GetActorLocation();
	RefreshGameData();
}

// Back from hiding (and from a window, a ladder, a keyhole; the rifle lets the player go): the eye height, the
// movement on, no hole, the cursor shown, standing, the fear on, the view free
void AHuman::Unhide()
{
	m_nHideState = 0;
	m_bRun = false;
	BaseEyeHeight = m_fBaseEyeHeight;
	GetCharacterMovement()->Activate(false);
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
	UCursor::GetInstance()->Show();
	UnCrouch(false);
	m_FearParams.m_bFear = true;
	for (int32 i = 0; i < 3; i++)
	{
		m_bFixAxis[i] = false;
	}
}

// (fixed: around the Euler angle the view has now)
void AHuman::SetFixRotation(bool bFix, int32 Axis, float Angle)
{
	m_bFixAxis[Axis] = bFix;
	if (bFix)
	{
		m_vFixRotation[Axis] = Controller->GetControlRotation().Euler()[Axis];
		m_vFixAngle[Axis] = Angle;
	}
}

// (each Euler angle the short way round)
FRotator AHuman::LerpRotation(const FRotator& A, const FRotator& B, float Alpha)
{
	const FVector vA = A.Euler();
	const FVector vB = B.Euler();
	FVector vResult;
	for (int32 i = 0; i < 3; i++)
	{
		vResult[i] = UFlatStatics::DiffAngle(vA[i], vB[i]) * Alpha + vA[i];
	}
	return FRotator::MakeFromEuler(vResult);
}

// The hands: HS_START_DRAG / HS_START_CHANGE start taking an object (the blueprint plays it), HS_CATCH puts it in the
// inventory, HS_THROW takes the selected item out (thrown after holding the drop input over 0.2 s, else put down),
// HS_CHANGE selects the slot to change to, HS_END_CHANGE holds the new item
void AHuman::SetHandsState(EHandsState NewState)
{
	if (m_eHandsState == NewState)
	{
		return;
	}
	EHandsState OldState = m_eHandsState;
	m_eHandsState = NewState;
	ChangeHandsState(OldState, NewState);
	UE_LOG(LogTemp, Warning, TEXT("HandleState=%s"), *HandsStateToString(m_eHandsState));
	// (the player's inventory)
	UInventory* pInv = UInventory::GetInventory(this);
	check(pInv);
	// what the new state does (HS_CHANGE and HS_END_CHANGE go straight on to the next: a recursive call)
	// (the rest are set by the blueprint as its animations go)
	switch (m_eHandsState)
	{
	// (the hands empty)
	case HS_EMPTY:
		// after a throw or a change: the next item into the hands
		if (m_nMemSlot != -1 && (OldState == HS_THROW || OldState == HS_WAIT_CHANGE))
		{
			// (the slot left by the throw)
			SelectSlot(m_nMemSlot);
		}
		break;
	// (the drag animation's end)
	case HS_CATCH:
		// the object taken: into the inventory, held; else it stays
		check(m_pMemDragObject);
		if (pInv->Add(m_pMemDragObject))
		{
			SetHandsState(HS_HOLD);
			m_pMemDragObject->GoToInventory(this);
		}
		m_pMemDragObject = nullptr;
		break;
	case HS_THROW:
	{
		int32 nNextSlot;
		AFlatActor* pItem = pInv->Retrieve(&nNextSlot);
		if (pItem)
		{
			StoreObject(pItem);
			if (m_fThrowTime > 0.2f)
			{
				// thrown from in front of the player (beyond the item's size) along the view, with the player's velocity
				FVector vEye;
				FRotator rEye;
				Controller->GetActorEyesViewPoint(vEye, rEye);
				const float fDistance = FMath::Max(pItem->GetPrimitiveComponent()->Bounds.GetBox().GetExtent().Size2D(), GetCapsuleComponent()->GetScaledCapsuleRadius()) +
					GetCapsuleComponent()->GetScaledCapsuleRadius();
				const FVector vLocation = GetActorLocation() + rEye.Vector() * fDistance;
				pItem->GetPrimitiveComponent()->SetPhysicsLinearVelocity(FVector::ZeroVector);
				pItem->SetActorLocation(vLocation);
				pItem->m_vStartLocation = GetActorLocation();
				const FVector vDirection = (vEye + rEye.Vector() * 175.0f - vLocation).GetSafeNormal();
				pItem->FlatComponent->m_vPendingLinearVelocity = GetVelocity() * 0.5f + vDirection * m_fPowerThrow;
				pItem->FlatComponent->m_fPendingLinearVelocityTime = 0.05f;
				AChildPapep* pPapep = Cast<AChildPapep>(pItem);
				if (!pPapep || !pPapep->bAircraft)
				{
					pItem->FlatComponent->m_vPendingAngularVelocity = FVector(UFlatStatics::Random(-1.0f, 1.0f), UFlatStatics::Random(-1.0f, 1.0f), UFlatStatics::Random(-1.0f, 1.0f)).GetSafeNormal() * 100.0f;
					pItem->FlatComponent->m_fPendingAngularVelocityTime = 0.05f;
				}
				else
				{
					// a paper aircraft flies straight
					pItem->SetActorRotation(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f));
				}
			}
		}
		if (nNextSlot != -1)
		{
			m_nMemSlot = nNextSlot;
		}
		break;
	}
	case HS_CHANGE:
		if (m_pMemDragObject)
		{
			SetHandsState(HS_START_DRAG);
		}
		else
		{
			pInv->SelectSlot(m_nMemSlot);
			m_nMemSlot = -1;
			SetHandsState(HS_WAIT_CHANGE);
		}
		break;
	case HS_END_CHANGE:
		SetHandsState(pInv->GetCurrentItem() ? HS_HOLD : HS_EMPTY);
		break;
	// used on something: out of the inventory, the slot of the next item kept
	case HS_APPLY:
		pInv->Retrieve(&m_nMemSlot);
		break;
	}
}

TEnumAsByte<EHandsState> AHuman::GetHandsState() const
{
	return m_eHandsState;
}


// The object being taken (HS_START_DRAG) or changed to (HS_WAIT_CHANGE: the item now selected); else none
AFlatActor* AHuman::GetDragObject() const
{
	if (m_eHandsState == HS_START_DRAG)
	{
		return m_pMemDragObject;
	}
	// (the inventory selected it already)
	if (m_eHandsState == HS_WAIT_CHANGE)
	{
		UInventory* pInv = UInventory::GetInventory((AHuman*)this);
		check(pInv);
		return pInv->GetCurrentItem();
	}
	// (not taking or changing)
	return NULL;
}

// Puts the object taken out of the inventory in front of the player: upright (its yaw kept), on the floor, the ceiling
// or a wall the view reaches within ActiveDistance (its bounds against it), else as far as the view reaches within
// PassiveDistance (looking down more than 60 degrees: at 60)
// The flat component then frees it to physics (FM_Free) 0.05 s later. Called for an item taken out of the
// inventory: UInventory, a throw (SetHandsState: then pushed)
void AHuman::StoreObject(AFlatActor* pObject)
{
	// (nothing to put)
	if (!pObject)
	{
		return;
	}
	// upright: only its yaw
	pObject->SetActorRotation(FRotator(0.0f, pObject->GetActorRotation().Yaw, 0.0f));
	// its bounds for that rotation, at rest
	Cast<UPrimitiveComponent>(pObject->GetRootComponent())->UpdateBounds();
	// (no velocity left)
	Cast<UPrimitiveComponent>(pObject->GetRootComponent())->SetPhysicsLinearVelocity(FVector::ZeroVector);
	// from the camera along the view
	const FVector vStart = Camera->GetComponentLocation();
	// the view
	FRotator rView = Controller->GetControlRotation();
	// (looking down more than 60 degrees: at 60)
	if (rView.Pitch > 180.0f && rView.Pitch < 300.0f)
	{
		// (-60)
		rView.Pitch = 300.0f;
	}
	// (the hit of the traces below)
	FHitResult Hit;
	FVector vOrigin;
	FVector vExtent;
	// its bounds: their center relative to its location, their extent
	pObject->GetActorBounds(true, vOrigin, vExtent);
	vOrigin -= pObject->GetTargetLocation();
	// (the object and the player ignored)
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(pObject);
	// (and the player)
	Params.AddIgnoredActor(this);
	// where it goes
	FVector vLocation;
	// against what the view reaches within ActiveDistance when its face is along an axis
	bool bPlaced = false;
	// (the physics channel)
	if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rView.Vector() * ActiveDistance, ECC_PhysicsBody, Params))
	{
		// against a floor or a ceiling, or a wall along an axis: its bounds against it, 1 up
		// (the face up: a floor, the object on it; down: a ceiling, the object under it)
		if ((Hit.ImpactNormal | FVector::UpVector) > 0.75f)
		{
			// its bounds' center on the point, half its height off the face, 1 up
			vLocation = Hit.ImpactPoint - vOrigin + FVector(0.0f, 0.0f, (Hit.ImpactNormal.Z > 0.0f ? 1.0f : -1.0f) * vExtent.Z) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
		else if (FMath::Abs(Hit.ImpactNormal | FVector::RightVector) > 0.75f)
		{
			// a wall across Y: half its width off it
			vLocation = Hit.ImpactPoint - vOrigin + FVector(0.0f, (Hit.ImpactNormal.Y > 0.0f ? 1.0f : -1.0f) * vExtent.Y, 0.0f) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
		else if (FMath::Abs(Hit.ImpactNormal | FVector::ForwardVector) > 0.75f)
		{
			// a wall across X: half its depth off it
			vLocation = Hit.ImpactPoint - vOrigin + FVector((Hit.ImpactNormal.X > 0.0f ? 1.0f : -1.0f) * vExtent.X, 0.0f, 0.0f) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
	}
	// else as far as the view reaches within PassiveDistance
	if (!bPlaced)
	{
		// (the same trace, PassiveDistance far)
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rView.Vector() * PassiveDistance, ECC_PhysicsBody, Params))
		{
			// back from the hit by a unit of the view and its horizontal size (taken off each axis)
			vLocation = Hit.Location - rView.Vector() - pObject->GetPrimitiveComponent()->Bounds.GetBox().GetExtent().Size2D();
		}
		else
		{
			// nothing: at the end of the view
			vLocation = vStart + rView.Vector() * PassiveDistance;
		}
	}
	// there
	pObject->SetActorLocation(vLocation);
	// (the log of the placement)
	UE_LOG(LogTemp, Warning, TEXT("ThrowInventoryItem p=%p pos=%s"), pObject, *pObject->GetActorLocation().ToString());
	// free (physics) again in 0.05 s
	pObject->FlatComponent->m_ePendingMode = EFlatMode::FM_Free;
	pObject->FlatComponent->m_fPendingModeTime = 0.05f;
}

// (the inventory widget's selected item)
AFlatActor* AHuman::GetCurrentItem()
{
	UInventory* pInv = UInventory::GetInventory(this);
	check(pInv);
	return pInv->GetCurrentItem();
}

// (ATraps: the player at a point of his path, at a key point)
bool AHuman::IsCylinderInside(const FVector& vLocation)
{
	return (GetActorLocation() - vLocation).Size2D() <= GetCapsuleComponent()->GetScaledCapsuleRadius() &&
		FMath::Abs(GetActorLocation().Z - vLocation.Z) <= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

bool AHuman::IsCylinderInside(AActor* pActor)
{
	return IsCylinderInside(pActor->GetActorLocation());
}