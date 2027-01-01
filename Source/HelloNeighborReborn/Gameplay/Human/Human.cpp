// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Human/Human.h"
#include "Framework/Util.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/PostProcessVolume.h"
#include "GameFramework/PhysicsVolume.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/SpringArmComponent.h"
#include "Landscape.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/FlatStatics.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Flour.h"
#include "Gameplay/Objects/Ladder.h"
#include "Gameplay/Objects/TeleportScene.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/Sosed/LogicVolume.h"
#include "Gameplay/Sosed/Point.h"
#include "Gameplay/Sosed/Room.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "UMG/Cursor.h"
#include "UMG/Inventory.h"

AHuman* AHuman::m_pThis = nullptr;

// number that means "the action key is not held"
static const float ACTION_NOT_HELD = -99999.0f;

AHuman::AHuman()
{
	Home = nullptr;
	m_fWalkSpeed = 460.0f;
	m_fRunSpeed = 805.0f;
	m_fThrowPower = 800.0f;
	m_pBananaStruct = nullptr;
	m_eHandsState = EHandsState::HS_EMPTY;
	m_pMemDragObject = nullptr;
	m_eNewSelectSlot = UInventory::ESlots::NOT_FREE_SLOT;
	m_eSpeed = ESpeedCharacter::WALK;
	m_fTimerHoldAction = ACTION_NOT_HELD;
	m_bGlue = false;
	m_bLoad = false;
	m_pTeleportScene = nullptr;
	PrimaryActorTick.bCanEverTick = true;
	m_bEvade = false;
	m_bEmission = false;

	GetCapsuleComponent()->SetCollisionProfileName(FName(TEXT("Human")));
	GetCapsuleComponent()->SetCanEverAffectNavigation(false);
	GetMesh()->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);

	AudioComponent1 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent1"));
	AudioComponent1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent2 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent2"));
	AudioComponent2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent3 = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent3"));
	AudioComponent3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	PassiveDistance = 170.0f;
	ActiveDistance = 220.0f;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetMesh(), FName(TEXT("Skt_Head")));
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->AttachToComponent(SpringArm, FAttachmentTransformRules::KeepRelativeTransform);
	BodyPointForScanner = CreateDefaultSubobject<USceneComponent>(TEXT("BodyPointForScanner"));
	BodyPointForScanner->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LegsPointForScanner = CreateDefaultSubobject<USceneComponent>(TEXT("LegsPointForScanner"));
	LegsPointForScanner->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	EmissionLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("EmissionLight"));
	EmissionLight->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	EmissionLight->SetVisibility(false);
}

AHuman::~AHuman()
{
	if (m_pBananaStruct)
	{
		delete m_pBananaStruct;
		m_pBananaStruct = nullptr;
	}
	// Only when it is really this one: the editor also cleans up old copies.
	if (m_pThis == this)
	{
		m_pThis = nullptr;
	}
}

void AHuman::BeginPlay()
{
	if (!m_pThis)
	{
		m_pThis = this;
	}
	Super::BeginPlay();
	AudioComponent1->SetSound(SosedNearSound1);
	AudioComponent1->Play();
	AudioComponent2->SetSound(SosedNearSound2);
	AudioComponent2->Play();
	AudioComponent3->SetSound(SosedNearSound3);
	AudioComponent3->Play();
	m_pSosed = ASosed::FindSosed();

	PostProcessFearDynamic = UMaterialInstanceDynamic::Create(m_FearParams.PostProcessMaterial, nullptr);
	for (TObjectIterator<APostProcessVolume> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			it->AddOrUpdateBlendable(PostProcessFearDynamic, 1.0f);
		}
	}
	gui.dropHoldTime = -1.0f;
	if (m_pBananaStruct)
	{
		delete m_pBananaStruct;
		m_pBananaStruct = nullptr;
	}
	srcBaseEyeHeight = BaseEyeHeight;
	m_eState = EHumanState::ES_NORMAL;
	m_fTimerHoldAction = ACTION_NOT_HELD;
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRefreshDelegate.AddUObject(this, &AHuman::Refresh);
	}
	Refresh();
	blockForward = false;

	TArray<ARoom*> Rooms;
	for (TObjectIterator<ARoom> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			Rooms.AddUnique(*it);
		}
	}
	UFlatStatics::SetRooms(Rooms);
}

void AHuman::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	m_EvadeParams.m_fTimerEscape -= DeltaTime;
	m_InvisibilityParams.m_fTimerNotMove += DeltaTime;

	// strong throw is loaded
	if (m_bPowerThrow && !m_PowerThrowParams.m_bShowEffect)
	{
		m_PowerThrowParams.m_fTimerWait -= DeltaTime;
		if (m_PowerThrowParams.m_fTimerWait <= 0.0f)
		{
			m_PowerThrowParams.m_bShowEffect = true;
			OnPowerThrowDone();
		}
	}

	// light that comes on when the mouse is shaken
	if (m_bEmission)
	{
		if (m_EmissionParams.m_fSensivityValue < 5.0f && m_EmissionParams.m_eState == FEmissionParams::LIGHT_OFF)
		{
			m_EmissionParams.m_fTimerMove = 0.0f;
		}
		else
		{
			switch (m_EmissionParams.m_eState)
			{
			case FEmissionParams::LIGHT_OFF:
				m_EmissionParams.m_fTimerMove += DeltaTime;
				if (m_EmissionParams.m_fTimerMove >= m_EmissionParams.m_fTimeMove)
				{
					m_EmissionParams.m_eState = FEmissionParams::LIGHT_INCREASE;
					m_EmissionParams.m_fTimer = 0.0f;
					EmissionLight->SetVisibility(true);
					EmissionLight->SetIntensity(0.0f);
				}
				break;
			case FEmissionParams::LIGHT_INCREASE:
				m_EmissionParams.m_fTimer += DeltaTime;
				EmissionLight->SetIntensity(FMath::Min(m_EmissionParams.m_fLightIntensity * m_EmissionParams.m_fTimer / m_EmissionParams.m_fTimeChangeLight, m_EmissionParams.m_fLightIntensity));
				if (m_EmissionParams.m_fTimer >= m_EmissionParams.m_fTimeChangeLight)
				{
					m_EmissionParams.m_eState = FEmissionParams::LIGHT_ON;
					m_EmissionParams.m_fTimer = m_EmissionParams.m_fTimeLenghtLight;
				}
				break;
			case FEmissionParams::LIGHT_ON:
				m_EmissionParams.m_fTimer -= DeltaTime;
				if (m_EmissionParams.m_fTimer <= 0.0f)
				{
					m_EmissionParams.m_eState = FEmissionParams::LIGHT_DECREASE;
					m_EmissionParams.m_fTimer = m_EmissionParams.m_fTimeChangeLight;
				}
				break;
			case FEmissionParams::LIGHT_DECREASE:
				m_EmissionParams.m_fTimer -= DeltaTime;
				if (m_EmissionParams.m_fTimer <= 0.0f)
				{
					m_EmissionParams.m_eState = FEmissionParams::LIGHT_OFF;
					m_EmissionParams.m_fTimerMove = 0.0f;
					EmissionLight->SetVisibility(false);
				}
				EmissionLight->SetIntensity(m_EmissionParams.m_fLightIntensity * m_EmissionParams.m_fTimer / m_EmissionParams.m_fTimeChangeLight);
				break;
			}
		}
	}

	if (m_eHandsState == EHandsState::HS_SWEEP)
	{
		gui.dropHoldTime += DeltaTime;
	}

	// the action key is held: takes the item or looks through the keyhole
	if (m_fTimerHoldAction >= 0.0f)
	{
		m_fTimerHoldAction += DeltaTime;
		if (m_fTimerHoldAction > 0.2f)
		{
			m_fTimerHoldAction = ACTION_NOT_HELD;
			TickHoldAction();
		}
	}

	if (camera.state == FCamera::ES_SHAKE)
	{
		camera.angle += DeltaTime * 32.0f * PI;
		camera.amplitude -= DeltaTime * 30.0f;
		if (camera.amplitude < 0.0f)
		{
			camera.amplitude = 0.0f;
			camera.state = FCamera::ES_NONE;
		}
		Camera->SetRelativeRotation(FRotator(0.0f, 0.0f, FMath::Sin(camera.angle) * camera.amplitude));
	}

	if (m_pSosed)
	{
		TickFear(DeltaTime);
	}

	// keeps the view inside the allowed angles
	FVector vEuler = Controller->GetControlRotation().Euler();
	for (int32 i = 0; i < 3; i++)
	{
		if (fixCamera[i])
		{
			const float fDelta = DiffAnglesDeg(fixCurCamera[i], vEuler[i]);
			if (FMath::Abs(fDelta) > fixCameraDelta[i])
			{
				vEuler[i] = fixCurCamera[i] + copysign(1.0, (double)fDelta) * fixCameraDelta[i];
			}
		}
	}
	Controller->SetControlRotation(FRotator::MakeFromEuler(vEuler));

	switch (m_eState)
	{
	case EHumanState::ES_NORMAL:
		TickRun(DeltaTime);
		break;
	case EHumanState::ES_MANTRAP:
		if (mantrap.m_CountClicksSpaces.Num() != 0)
		{
			if (mantrap.m_CountClicksSpaces[0] - GetWorld()->GetRealTimeSeconds() >= 4.0f)
			{
				mantrap.m_CountClicksSpaces.RemoveAt(0);
			}
		}
		break;
	case EHumanState::ES_CUPBOARD:
		TickCupboard(DeltaTime);
		break;
	case EHumanState::ES_DEATH:
		if (death.state == FDeath::ES_ROTATE)
		{
			death.m_fAlpha += DeltaTime * 500.0f / FMath::Abs(death.m_fYawStart - death.m_fYawEnd);
			if (death.m_fAlpha >= 1.0f)
			{
				death.m_fAlpha = 1.0f;
				death.state = FDeath::ES_PAUSE;
			}
			FRotator rView = Controller->GetControlRotation();
			rView.Yaw = (death.m_fYawEnd - death.m_fYawStart) * death.m_fAlpha + death.m_fYawStart;
			Controller->SetControlRotation(rView);
		}
		else if (death.state == FDeath::ES_PAUSE)
		{
			death.timer += DeltaTime;
			if (death.timer > 0.65f)
			{
				death.state = FDeath::ES_DONE;
			}
		}
		break;
	case EHumanState::ES_SLIDEBANANA:
		m_pBananaStruct->m_fTimeSlipping += DeltaTime;
		if (m_pBananaStruct->m_fTotatlTimeSlipping > m_pBananaStruct->m_fTimeSlipping)
		{
			AddMovementInput(m_pBananaStruct->m_vSlideDir);
		}
		else
		{
			delete m_pBananaStruct;
			m_pBananaStruct = nullptr;
			m_eState = EHumanState::ES_NORMAL;
		}
		break;
	case EHumanState::ES_STUN:
		stunTimer -= DeltaTime;
		if (stunTimer <= 0.0f)
		{
			m_eState = EHumanState::ES_NORMAL;
		}
		break;
	case EHumanState::ES_PEEP:
		TickPeep(DeltaTime);
		break;
	case EHumanState::ES_WINDOW:
		TickWindow(DeltaTime);
		break;
	case EHumanState::ES_EVADE:
		if (m_EvadeParams.m_CountClicks.Num() != 0)
		{
			if (m_EvadeParams.m_CountClicks[0] - GetWorld()->GetRealTimeSeconds() >= m_EvadeParams.m_fTimePress)
			{
				m_EvadeParams.m_CountClicks.RemoveAt(0);
			}
		}
		m_EvadeParams.m_fTimerWaitTimeCatch -= DeltaTime;
		if (m_EvadeParams.m_fTimerWaitTimeCatch < 0.0f)
		{
			Die();
		}
		break;
	case EHumanState::ES_UNDERBED:
		TickUnderBed(DeltaTime);
		break;
	default:
		break;
	}

	if (!postMode.done)
	{
		postMode.done = true;
	}

	if (GetVelocity().Size() > 0.0f)
	{
		move.stepDistance += (GetActorLocation() - move.lastLocation).Size2D();
		move.lastLocation = GetActorLocation();
		if (move.stepDistance > 200.0f)
		{
			move.stepDistance = 0.0f;
			const FSound* pSound = runActive ? &RunStepSound : (GetMovementComponent()->IsCrouching() ? &CrouchStepSound : &WalkStepSound);
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.1f);
			if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_WorldStatic, Params) && Hit.GetActor() &&
				!Hit.GetActor()->GetClass()->IsChildOf<ALandscape>())
			{
				UGameplayStatics::PlaySound2D(GetWorld(), pSound->Sound);
				UFlatStatics::PlaySound(GetWorld(), *pSound, nullptr, false, FVector::ZeroVector, true, GetActorLocation());
			}
		}
	}

	bool bCursor = false;
	FHitResult Hit;
	if (CastForFlat(Hit, true))
	{
		AActor* pActor = Hit.GetActor();
		if (pActor && pActor->IsA<AFlatActor>() && ((AFlatActor*)pActor)->IsPickUp())
		{
			bCursor = ((AFlatActor*)pActor)->IsActionComponent(Hit.GetComponent());
		}
	}
	UCursor::GetInstance()->SetCursor(bCursor ? UCursor::INTERACTIVE : UCursor::NORMAL);
}

void AHuman::TickHoldAction()
{
	FHitResult Hit;
	if ((m_eHandsState != EHandsState::HS_EMPTY && m_eHandsState != EHandsState::HS_HOLD) || !CastForFlat(Hit, false))
	{
		return;
	}
	AFlatActor* pObject = Cast<AFlatActor>(Hit.GetActor());
	ADoor* pDoor = Cast<ADoor>(pObject);
	if (pObject)
	{
		ATrap* pTrap = Cast<ATrap>(pObject);
		if (pTrap)
		{
			if (pTrap->GetGrabObject() && pTrap->GetGrabObject() != pTrap)
			{
				pObject = pTrap->GetGrabObject();
			}
			else if (pTrap->GetTrapState() != ETrapState::TS_CLOSE)
			{
				pObject = nullptr;
			}
		}
	}
	if (pObject && pObject->FlatComponent->Type == EFlatType::FT_Physic && pObject->IsPickUp())
	{
		UInventory* pInventory = GetInventory();
		if (pInventory->GetFreeSlot() != UInventory::ESlots::NOT_FREE_SLOT)
		{
			m_pMemDragObject = pObject;
			if (pObject->FlatComponent->Mode == EFlatMode::FM_SosedBelt && m_pSosed)
			{
				m_pSosed->GetBehavior()->NotifyEffect(ESosedEffect::SF_LeftObject, pObject);
			}
			SetHandsState(pInventory->GetCurrentObject() ? EHandsState::HS_START_CHANGE : EHandsState::HS_START_DRAG);
		}
	}
	else if (pDoor && pDoor->GetDoorState() == EDoorState::DS_CLOSE)
	{
		Peep(pDoor);
	}
}

void AHuman::TickFear(float DeltaTime)
{
	float fFear = 0.0f;
	float fSoundSpeed = 1.0f;
	ARoom* pSosedRoom = UFlatStatics::FindRoom(m_pSosed->GetActorLocation());
	ARoom* pRoom = UFlatStatics::FindRoom(Camera->GetComponentLocation());
	if (m_FearParams.m_bEnable)
	{
		if (pSosedRoom && pSosedRoom == pRoom)
		{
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
		else if (pRoom && m_FearParams.m_pOverlapDoor && pRoom->IsMyDoor(m_FearParams.m_pOverlapDoor))
		{
			fFear = m_FearParams.DoorFear;
		}
		else if (!pSosedRoom && !pRoom)
		{
			const float fDistance = (GetActorLocation() - m_pSosed->GetActorLocation()).Size();
			fFear = 1.0f;
			if (fDistance > m_FearParams.MinDistance)
			{
				if (fDistance > m_FearParams.MaxDistance)
				{
					fFear = 0.0f;
				}
				else
				{
					fFear = 1.0f - (fDistance - m_FearParams.MinDistance) * 0.75f / (m_FearParams.MaxDistance - m_FearParams.MinDistance);
				}
			}
		}
		if (m_pSosed->GetBehavior() && m_pSosed->GetBehavior()->GetMode() == EBehaviorMode::BM_Attack)
		{
			fFear = FMath::Max(fFear, 0.5f);
			fSoundSpeed = 4.0f;
		}
	}

	const float fStep = DeltaTime * 2.0f;
	if (FMath::Abs(fFear - m_FearParams.m_fCurValue) > fStep)
	{
		m_FearParams.m_fCurValue += copysignf(1.0f, fFear - m_FearParams.m_fCurValue) * fStep;
	}
	else
	{
		m_FearParams.m_fCurValue = fFear;
	}
	if (m_EvadeParams.m_fTimerEscape > 0.0f)
	{
		m_FearParams.m_fCurValue = FMath::Max(m_EvadeParams.m_fTimerEscape / m_EvadeParams.m_fTimeEscape * 0.7f, m_FearParams.m_fCurValue);
	}
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Fear")), m_FearParams.m_fCurValue);

	if (m_FearParams.m_fCurValue > 0.0f)
	{
		if (m_FearParams.cameraTimer >= 0.0f)
		{
			FVector vShake = m_FearParams.CurRotation.Euler();
			const FVector vTarget = m_FearParams.TgrRotation.Euler();
			for (int32 i = 0; i < 3; i++)
			{
				const float fDelta = DiffAnglesDeg(vShake[i], vTarget[i]);
				if (FMath::Abs(fDelta) > DeltaTime * 180.0f)
				{
					vShake[i] += copysignf(1.0f, fDelta) * DeltaTime * 180.0f;
				}
				else
				{
					vShake[i] = vTarget[i];
				}
			}
			m_FearParams.cameraTimer -= DeltaTime;
			m_FearParams.CurRotation = FRotator::MakeFromEuler(vShake);
			Camera->SetRelativeRotation(m_FearParams.CurRotation);
			if (m_FearParams.cameraTimer <= 0.0f)
			{
				m_FearParams.cameraTimer = 0.03f;
				const float fAmplitude = FMath::Pow(m_FearParams.m_fCurValue, 3.0f) * 0.35f;
				m_FearParams.TgrRotation = FRotator(FMath::FRand() * 2.0f - 1.0f, FMath::FRand() * 2.0f - 1.0f, 0.0f).GetNormalized() * fAmplitude;
			}
		}
		else
		{
			m_FearParams.cameraTimer = 0.0f;
			m_FearParams.CurRotation = FRotator::ZeroRotator;
			Camera->SetRelativeRotation(FRotator::ZeroRotator);
		}
	}
	else if (m_FearParams.cameraTimer >= 0.0f)
	{
		m_FearParams.cameraTimer = -1.0f;
	}

	const float fSoundStep = DeltaTime * 0.5f * fSoundSpeed;
	if (FMath::Abs(fFear - m_FearParams.curSound) > fSoundStep)
	{
		m_FearParams.curSound += copysignf(1.0f, fFear - m_FearParams.curSound) * fSoundStep;
	}
	else
	{
		m_FearParams.curSound = fFear;
	}
	float fVolume = FMath::Clamp(m_FearParams.curSound / 0.33f, 0.0f, 1.0f);
	if (fVolume != AudioComponent1->VolumeMultiplier)
	{
		AudioComponent1->SetVolumeMultiplier(fVolume);
	}
	fVolume = FMath::Clamp((m_FearParams.curSound - 0.33f) / 0.33f, 0.0f, 1.0f);
	if (fVolume != AudioComponent2->VolumeMultiplier)
	{
		AudioComponent2->SetVolumeMultiplier(fVolume);
	}
	fVolume = FMath::Clamp((m_FearParams.curSound - 0.66f) / 0.33f, 0.0f, 1.0f);
	if (fVolume != AudioComponent3->VolumeMultiplier)
	{
		AudioComponent3->SetVolumeMultiplier(fVolume);
	}
}

void AHuman::TickRun(float DeltaTime)
{
	const bool bCrouching = GetMovementComponent()->IsCrouching();
	if (runButton && !runActive && !bCrouching)
	{
		runActive = true;
		runBaseEye = BaseEyeHeight;
		runAngle = 0.0f;
		SetSpeed(ESpeedCharacter::RUN);
	}
	else if ((!runButton || bCrouching) && runActive)
	{
		runButton = false;
		runActive = false;
		if (!bCrouching)
		{
			SetSpeed(ESpeedCharacter::WALK);
		}
		BaseEyeHeight = runBaseEye;
		FRotator rView = Controller->GetControlRotation();
		rView.Roll = 0.0f;
		Controller->SetControlRotation(rView);
	}
	if (runActive)
	{
		runAngle += GetVelocity().Size() * DeltaTime * (PI / 180.0f);
		BaseEyeHeight = FMath::Sin(runAngle) * 10.0f + runBaseEye;
		FRotator rView = Controller->GetControlRotation();
		rView.Roll = FMath::Sin(runAngle * 0.5f);
		Controller->SetControlRotation(rView);
	}
}

void AHuman::TickWindow(float DeltaTime)
{
	if (window.state == FWindow::ES_TO_LINE)
	{
		const FVector vTarget = window.center + window.frontDir * window.distance;
		const FRotator rTarget = (-window.frontDir).Rotation();
		window.alpha = FMath::Min(window.alpha + DeltaTime * 5.0f, 1.0f);
		SetActorLocation(FMath::Lerp(window.srcLocation, FVector(vTarget.X, vTarget.Y, GetActorLocation().Z), window.alpha));
		Controller->SetControlRotation(LerpRotators(window.srcRotation, rTarget, window.alpha));
		if (window.alpha >= 1.0f)
		{
			window.srcLocation = GetActorLocation();
			window.srcRotation = Controller->GetControlRotation();
			window.alpha = 0.0f;
			window.state = FWindow::ES_TO_DOWN;
		}
	}
	else if (window.state == FWindow::ES_TO_DOWN)
	{
		const FRotator rTarget = window.srcRotation;
		const FVector vTarget = window.srcLocation - FVector(0.0f, 0.0f, 15.0f);
		window.alpha = FMath::Min(window.alpha + DeltaTime * 5.0f, 1.0f);
		SetActorLocation(FMath::Lerp(window.srcLocation, vTarget, window.alpha));
		Controller->SetControlRotation(LerpRotators(window.srcRotation, rTarget, window.alpha));
		if (window.alpha >= 1.0f)
		{
			window.srcLocation = GetActorLocation();
			window.srcRotation = Controller->GetControlRotation();
			window.alpha = 0.0f;
			window.state = FWindow::ES_TO_CENTER;
		}
	}
	else if (window.state == FWindow::ES_TO_CENTER)
	{
		const FRotator rTarget = window.srcRotation - FRotator(15.0f, 0.0f, 0.0f);
		window.alpha = FMath::Min(window.alpha + DeltaTime * 5.0f, 1.0f);
		SetActorLocation(FMath::Lerp(window.srcLocation, window.center, window.alpha));
		Controller->SetControlRotation(LerpRotators(window.srcRotation, rTarget, window.alpha));
		if (window.alpha >= 1.0f)
		{
			window.srcLocation = GetActorLocation();
			window.srcRotation = Controller->GetControlRotation();
			window.alpha = 0.0f;
			window.state = FWindow::ES_TO_DOWN2;
		}
	}
	else if (window.state == FWindow::ES_TO_DOWN2)
	{
		const FRotator rTarget = window.srcRotation + FRotator(15.0f, 0.0f, 0.0f);
		FVector vTarget = window.center - window.frontDir * window.distance;
		vTarget.Z = GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + window.floorZ;
		window.alpha = FMath::Min(window.alpha + DeltaTime * 5.0f, 1.0f);
		SetActorLocation(FMath::Lerp(window.srcLocation, vTarget, window.alpha));
		Controller->SetControlRotation(LerpRotators(window.srcRotation, rTarget, window.alpha));
		if (window.alpha >= 1.0f)
		{
			window.srcLocation = GetActorLocation();
			window.state = FWindow::ES_LANDING;
			window.alpha = 0.0f;
		}
	}
	else if (window.state == FWindow::ES_LANDING)
	{
		window.alpha += PI * 5.0f * DeltaTime;
		if (window.alpha > PI)
		{
			window.alpha = PI;
		}
		SetActorLocation(window.srcLocation - FVector(0.0f, 0.0f, FMath::Sin(window.alpha) * 20.0f));
		if (window.alpha >= PI)
		{
			ResetState();
		}
	}
}

void AHuman::TickPeep(float DeltaTime)
{
	if (peep.state != FPeep::ES_EXTREME_UP && peep.pDoor->IsOpen())
	{
		Unpeep(true);
	}
	if (peep.state == FPeep::ES_DOWN)
	{
		bool bReady = true;
		const float fSide = peep.front ? 1.0f : -1.0f;
		const FVector vLocation = peep.pDoor->GetWorldDirectionOpen() * 50.0f * fSide + peep.pDoor->GetPosKeyHole();
		const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
		const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
		const float fStep = DeltaTime * 400.0f;
		if ((vLocal - vCamera).Size() <= fStep)
		{
			Camera->SetRelativeLocation(vLocal);
			peep.holeLocation = vCamera;
		}
		else
		{
			Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
			bReady = false;
		}
		const FVector vTarget = (peep.pDoor->GetWorldDirectionOpen() * (peep.front ? -1.0f : 1.0f)).Rotation().Euler();
		FVector vView = Controller->GetControlRotation().Euler();
		const float fAngleStep = DeltaTime * 90.0f;
		for (int32 i = 0; i < 3; i++)
		{
			const float fDelta = DiffAnglesDeg(vView[i], vTarget[i]);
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
		if (bReady)
		{
			UCursor::GetInstance()->Hide();
			peep.state = FPeep::ES_FORWARD;
		}
	}
	else if (peep.state == FPeep::ES_FORWARD)
	{
		const FVector vLocation = peep.pDoor->GetWorldDirectionOpen() * 40.0f * (peep.front ? -1.0f : 1.0f) + peep.pDoor->GetPosKeyHole();
		const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
		const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
		const float fStep = DeltaTime * 400.0f;
		if ((vLocal - vCamera).Size() <= fStep)
		{
			WidgetKeyHole(1.0f, true);
			Camera->SetRelativeLocation(vLocal);
			const FVector vWorld = Camera->GetComponentLocation();
			SetActorLocation(peep.pDoor->GetActorLocation() + peep.pDoor->GetWorldDirectionOpen() * 100.0f * (peep.front ? 1.0f : -1.0f));
			Camera->SetRelativeLocation(SpringArm->GetComponentTransform().Inverse().TransformPosition(vWorld));
			peep.holeLocation = Camera->GetRelativeTransform().GetLocation();
			peep.state = FPeep::ES_DONE;
		}
		else
		{
			WidgetKeyHole((peep.holeLocation - vCamera).Size() / (peep.holeLocation - vLocal).Size(), true);
			Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
		}
	}
	else if (peep.state == FPeep::ES_DONE)
	{
		const FRotator rBase = peep.front ? FRotator(0.0f, 180.0f, 0.0f) : FRotator::ZeroRotator;
		const FRotator rTarget = peep.pDoor->GetWorldDirectionOpen().Rotation() + rBase;
		FRotator rView = Controller->GetControlRotation();
		float fDelta = DiffAnglesDeg(rTarget.Yaw, rView.Yaw);
		if (FMath::Abs(fDelta) > 25.0f)
		{
			rView.Yaw = copysignf(1.0f, fDelta) * 25.0f + rTarget.Yaw;
		}
		fDelta = DiffAnglesDeg(rTarget.Pitch, rView.Pitch);
		if (FMath::Abs(fDelta) > 10.0f)
		{
			rView.Pitch = copysignf(1.0f, fDelta) * 10.0f + rTarget.Pitch;
		}
		Controller->SetControlRotation(rView);
	}
	else if (peep.state == FPeep::ES_BACK)
	{
		const FVector vLocation = peep.pDoor->GetWorldDirectionOpen() * 50.0f * (peep.front ? 1.0f : -1.0f) + peep.pDoor->GetActorLocation();
		const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
		const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
		const float fStep = DeltaTime * 400.0f;
		if ((vLocal - vCamera).Size() <= fStep)
		{
			WidgetKeyHole(0.0f, true);
			Camera->SetRelativeLocation(vLocal);
			peep.upStart = Camera->GetComponentLocation();
			peep.state = FPeep::ES_UP;
			UCursor::GetInstance()->Show();
		}
		else
		{
			WidgetKeyHole(1.0f - (peep.holeLocation - vCamera).Size() / (peep.holeLocation - vLocal).Size(), true);
			Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
		}
	}
	else if (peep.state == FPeep::ES_UP || peep.state == FPeep::ES_EXTREME_UP)
	{
		const float fStep = DeltaTime * (peep.state == FPeep::ES_UP ? 400.0f : 600.0f);
		const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
		if ((peep.srcLocation - vCamera).Size() <= fStep)
		{
			peep.state = FPeep::ES_NONE;
			Camera->SetRelativeLocation(peep.srcLocation);
			ResetState();
		}
		else
		{
			Camera->SetRelativeLocation(vCamera + (peep.srcLocation - vCamera).GetSafeNormal() * fStep);
		}
	}
}

void AHuman::TickCupboard(float DeltaTime)
{
	if (cupboard.state == FCupboard::ES_TO_CENTER)
	{
		if (cupboard.pCupboard->IsOpen())
		{
			const float fStep = DeltaTime * 500.0f;
			if ((GetActorLocation() - cupboard.tgrLocation).Size() <= fStep)
			{
				cupboard.state = FCupboard::ES_ROTATION;
				cupboard.inputMovement = FVector::ZeroVector;
				SetActorLocation(cupboard.tgrLocation);
			}
			else
			{
				SetActorLocation(GetActorLocation() + (cupboard.tgrLocation - GetActorLocation()).GetSafeNormal() * fStep);
			}
		}
	}
	else if (cupboard.state == FCupboard::ES_ROTATION)
	{
		const float fStep = DeltaTime * 720.0f;
		FRotator rView = Controller->GetControlRotation();
		const float fYaw = DiffAnglesDeg(rView.Yaw, cupboard.pCupboard->GetActorRotation().Yaw + 90.0f);
		if (FMath::Abs(fYaw) > fStep)
		{
			rView.Yaw += copysignf(1.0f, fYaw) * fStep;
		}
		const float fPitch = DiffAnglesDeg(rView.Pitch, 0.0f);
		if (FMath::Abs(fPitch) > fStep)
		{
			rView.Pitch += copysignf(1.0f, fPitch) * fStep;
		}
		if (FMath::Abs(fYaw) <= fStep && FMath::Abs(fPitch) <= fStep)
		{
			cupboard.state = FCupboard::ES_INNER;
			cupboard.pCupboard->SetDoorState(EDoorState::DS_CLOSING);
			Controller->SetControlRotation(FRotator(0.0f, cupboard.pCupboard->GetActorRotation().Yaw + 90.0f, 0.0f));
			SetFixCamera(true, 2, 20.0f);
			SetFixCamera(true, 1, 10.0f);
		}
		else
		{
			Controller->SetControlRotation(rView);
		}
	}
	else if (cupboard.state == FCupboard::ES_INNER)
	{
		// small steps to the left and right inside
		if (cupboard.inputMovement != FVector::ZeroVector)
		{
			const FVector vForward = cupboard.pCupboard->GetActorRotation().Vector();
			const FVector vMove = cupboard.inputMovement.GetSafeNormal();
			const FVector vLocation = GetActorLocation();
			SetActorLocation(GetActorLocation() + vForward * (vForward | vMove) * 5.0f * DeltaTime);
			if ((GetActorLocation() - cupboard.tgrLocation).Size() >= 5.0f)
			{
				SetActorLocation(vLocation);
			}
			cupboard.inputMovement = FVector::ZeroVector;
		}
	}
	else if (cupboard.state == FCupboard::ES_OUT && cupboard.pCupboard->IsOpen())
	{
		const float fStep = DeltaTime * 500.0f;
		if ((cupboard.tgrLocation - GetActorLocation()).Size() > fStep)
		{
			SetActorLocation(GetActorLocation() + (cupboard.tgrLocation - GetActorLocation()).GetSafeNormal() * fStep);
		}
		else
		{
			cupboard.pCupboard->SetDoorState(EDoorState::DS_CLOSING);
			SetActorLocation(cupboard.tgrLocation);
			ResetState();
			m_bHandsDrop = false;
		}
	}
}

void AHuman::TickUnderBed(float DeltaTime)
{
	switch (m_UnderBedStruct.m_eState)
	{
	case FUnderBed::IN_DOWN:
		m_UnderBedStruct.m_fAlpha += DeltaTime * m_UnderBedStruct.m_pBed->GetSpeedCharacterMove();
		if (m_UnderBedStruct.m_fAlpha >= 1.0f)
		{
			m_UnderBedStruct.m_eState = FUnderBed::IN_FORWARD;
			m_UnderBedStruct.m_fAlpha = 0.0f;
			m_UnderBedStruct.m_vStart = m_UnderBedStruct.m_vEnd;
			m_UnderBedStruct.m_vEnd = m_UnderBedStruct.m_pBed->GetCharacterPointPos();
			FRotator rView = Controller->GetControlRotation();
			rView.Pitch = 0.0f;
			rView.Roll = 0.0f;
			Controller->SetControlRotation(rView);
		}
		break;
	case FUnderBed::IN_FORWARD:
		m_UnderBedStruct.m_fAlpha += DeltaTime * m_UnderBedStruct.m_pBed->GetSpeedCharacterMove();
		if (m_UnderBedStruct.m_fAlpha >= 1.0f)
		{
			m_UnderBedStruct.m_eState = FUnderBed::HIDE;
			m_UnderBedStruct.m_fAlpha = 1.0f;
		}
		break;
	case FUnderBed::RESEARCH:
	{
		// looks for a free place in front of the player to come out
		const FVector vForward = GetActorForwardVector();
		const FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(m_pSosed);
		Params.AddIgnoredActor(m_UnderBedStruct.m_pBed);
		const FVector vTrace = m_UnderBedStruct.m_vEnd + FVector(0.0f, 0.0f, 100.0f);
		GetWorld()->LineTraceSingleByChannel(Hit, vTrace, vTrace - FVector(0.0f, 0.0f, 1000.0f), ECC_WorldStatic, Params);

		const FVector vBase(m_UnderBedStruct.m_vEnd.X, m_UnderBedStruct.m_vEnd.Y, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 20.0f + Hit.ImpactPoint.Z);
		TArray<FOverlapResult> Overlaps;
		FVector vPoint;
		float fDistance = 50.0f;
		bool bLastBed = false;
		bool bFound = false;
		do
		{
			vPoint = vBase + vForward * fDistance;
			m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, vPoint, FRotator::ZeroRotator.Quaternion(), ECC_Visibility, Shape);
			bool bBed = false;
			bool bBlocked = false;
			for (const FOverlapResult& Overlap : Overlaps)
			{
				if (Overlap.GetActor() == m_UnderBedStruct.m_pBed)
				{
					bBed = true;
				}
				else if (Overlap.GetComponent())
				{
					bBlocked = Overlap.GetComponent()->Mobility != EComponentMobility::Movable;
				}
			}
			if (!bBed && bLastBed)
			{
				bFound = !bBlocked;
				break;
			}
			fDistance += 20.0f;
			bLastBed = bBed;
		}
		while (fDistance < 500.0f);

		if (bFound)
		{
			m_UnderBedStruct.m_vStart = m_UnderBedStruct.m_vEnd;
			m_UnderBedStruct.m_vEnd.X = vPoint.X;
			m_UnderBedStruct.m_vEnd.Y = vPoint.Y;
			m_UnderBedStruct.m_eState = FUnderBed::OUT_FORWARD;
			m_UnderBedStruct.m_fAlpha = 0.0f;
		}
		else
		{
			m_UnderBedStruct.m_eState = FUnderBed::HIDE;
		}
		break;
	}
	case FUnderBed::OUT_FORWARD:
		m_UnderBedStruct.m_fAlpha += DeltaTime * m_UnderBedStruct.m_pBed->GetSpeedCharacterMove();
		if (m_UnderBedStruct.m_fAlpha >= 1.0f)
		{
			m_UnderBedStruct.m_eState = FUnderBed::OUT_UP;
			m_UnderBedStruct.m_fAlpha = 0.0f;
			m_UnderBedStruct.m_vStart = m_UnderBedStruct.m_vEnd;
			m_UnderBedStruct.m_vEnd.Z += GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 10.0f;
		}
		break;
	case FUnderBed::OUT_UP:
		m_UnderBedStruct.m_fAlpha += DeltaTime * m_UnderBedStruct.m_pBed->GetSpeedCharacterMove();
		if (m_UnderBedStruct.m_fAlpha >= 1.0f)
		{
			m_UnderBedStruct.m_eState = FUnderBed::OUT_BED;
			m_UnderBedStruct.m_fAlpha = 1.0f;
			m_UnderBedStruct.m_pBed = nullptr;
			m_eState = EHumanState::ES_NORMAL;
			GetCharacterMovement()->Activate();
		}
		break;
	default:
		break;
	}
	SetActorLocation(FMath::Lerp(m_UnderBedStruct.m_vStart, m_UnderBedStruct.m_vEnd, m_UnderBedStruct.m_fAlpha));
}

void AHuman::SetupPlayerInputComponent(UInputComponent* pInputComponent)
{
	Super::SetupPlayerInputComponent(pInputComponent);
	pInputComponent->BindAxis("InputTurnX", this, &AHuman::InputTurnX);
	pInputComponent->BindAxis("InputTurnY", this, &AHuman::InputTurnY);
	pInputComponent->BindAxis("InputMoveFront", this, &AHuman::InputMoveFront);
	pInputComponent->BindAxis("InputMoveBack", this, &AHuman::InputMoveFront);
	pInputComponent->BindAxis("InputMoveRight", this, &AHuman::InputMoveRight);
	pInputComponent->BindAxis("InputMoveLeft", this, &AHuman::InputMoveRight);
	pInputComponent->BindAction("InputFront", IE_Released, this, &AHuman::InputFrontEnd);
	pInputComponent->BindAction("InputAction", IE_Pressed, this, &AHuman::InputActionStart);
	pInputComponent->BindAction("InputAction", IE_Released, this, &AHuman::InputActionEnd);
	pInputComponent->BindAction("InputDrop", IE_Pressed, this, &AHuman::InputDropStart);
	pInputComponent->BindAction("InputDrop", IE_Released, this, &AHuman::InputDropEnd);
	pInputComponent->BindAction("InputApply", IE_Pressed, this, &AHuman::InputApplyStart);
	pInputComponent->BindAction("InputApply", IE_Released, this, &AHuman::InputApplyEnd);
	pInputComponent->BindAction("InputJump", IE_Pressed, this, &AHuman::InputJump);
	pInputComponent->BindAction("InputRun", IE_Pressed, this, &AHuman::InputRunStart);
	pInputComponent->BindAction("InputRun", IE_Released, this, &AHuman::InputRunEnd);
	pInputComponent->BindAction("InputCrouch", IE_Pressed, this, &AHuman::InputCrouch);
	pInputComponent->BindAction("InputSlot1", IE_Pressed, this, &AHuman::InputSlot1);
	pInputComponent->BindAction("InputSlot2", IE_Pressed, this, &AHuman::InputSlot2);
	pInputComponent->BindAction("InputSlot3", IE_Pressed, this, &AHuman::InputSlot3);
	pInputComponent->BindAction("InputSlot4", IE_Pressed, this, &AHuman::InputSlot4);
}

void AHuman::Load(const FJsonObject* pJsonObject, const TSharedPtr<FJsonObject>* pJsonMap)
{
	if (!pJsonObject)
	{
		return;
	}
	if (pJsonMap)
	{
		UInventory* pInventory = GetInventory();
		const TSharedPtr<FJsonObject> pJsonInventory = (*pJsonMap)->GetObjectField(TEXT("HumanInventory"));
		if (pJsonInventory.IsValid())
		{
			pInventory->Load(pJsonInventory.Get());
			int32 nSlot = 0;
			pJsonInventory->TryGetNumberField(TEXT("SelectSlot"), nSlot);
			SelectInventoryItem((UInventory::ESlots)nSlot);
		}
		FString srTeleport;
		if ((*pJsonMap)->TryGetStringField(TEXT("HumanTeleport"), srTeleport))
		{
			m_pTeleportScene = FindActorByName<ATeleportScene>(srTeleport);
			if (m_pTeleportScene)
			{
				SetActorLocation(m_pTeleportScene->GetPosSpawnPoint());
				m_pTeleportScene = nullptr;
			}
		}
	}
	pJsonObject->TryGetBoolField(TEXT("Evade"), m_bEvade);
	pJsonObject->TryGetBoolField(TEXT("DoubleJump"), m_bDoubleJump);
	pJsonObject->TryGetBoolField(TEXT("Invisibility"), m_bInvisibility);
	pJsonObject->TryGetBoolField(TEXT("PowerThrow"), m_bPowerThrow);
	pJsonObject->TryGetBoolField(TEXT("Emission"), m_bEmission);

	const TArray<TSharedPtr<FJsonValue>>* pFears = nullptr;
	if (pJsonObject->TryGetArrayField(TEXT("FearOvercome"), pFears))
	{
		for (TSharedPtr<FJsonValue> pFear : *pFears)
		{
			m_FearOvercome.AddUnique(FName(*pFear->AsString()));
		}
		// a fear that was beaten can't be entered again
		for (TObjectIterator<ATeleportScene> it; it; ++it)
		{
			if (it->IsActorInitialized() && it->HasActorBegunPlay() && !it->IsPendingKillPending())
			{
				for (const FName& Scene : m_FearOvercome)
				{
					if (it->GetNameScene() == Scene)
					{
						it->Destroy();
						break;
					}
				}
			}
		}
	}
	OnLoad(FJSON(pJsonObject), FJSON(pJsonMap && pJsonMap->IsValid() ? pJsonMap->Get() : nullptr));
	m_bLoad = true;
}

void AHuman::LoadPost()
{
	OnPostLoad();
}

void AHuman::Save(FJsonObject* pJsonObject, FJsonObject* pJsonMap) const
{
	if (!pJsonObject || !pJsonMap)
	{
		return;
	}
	pJsonObject->SetStringField(TEXT("ClassGeneratedBy"), GetClass()->ClassGeneratedBy ? GetClass()->ClassGeneratedBy->GetName() : FString());
	if (m_pTeleportScene)
	{
		pJsonMap->SetStringField(TEXT("HumanTeleport"), m_pTeleportScene->GetName());
	}
	TSharedPtr<FJsonObject> pJsonInventory = MakeShareable(new FJsonObject());
	pJsonMap->SetObjectField(TEXT("HumanInventory"), pJsonInventory);
	const_cast<AHuman*>(this)->GetInventory()->Save(pJsonInventory.Get());
	pJsonObject->SetBoolField(TEXT("Evade"), m_bEvade);
	pJsonObject->SetBoolField(TEXT("DoubleJump"), m_bDoubleJump);
	pJsonObject->SetBoolField(TEXT("Invisibility"), m_bInvisibility);
	pJsonObject->SetBoolField(TEXT("PowerThrow"), m_bPowerThrow);
	pJsonObject->SetBoolField(TEXT("Emission"), m_bEmission);
	TArray<TSharedPtr<FJsonValue>> Fears;
	for (const FName& Scene : m_FearOvercome)
	{
		TSharedPtr<FJsonValue> pFear = MakeShareable(new FJsonValueString(Scene.ToString()));
		Fears.Add(pFear);
	}
	pJsonObject->SetArrayField(TEXT("FearOvercome"), Fears);
	OnSave(FJSON(pJsonObject), FJSON(pJsonMap));
}

void AHuman::Mantrap(ATrap* pTrap)
{
	mantrap.m_pTrap = pTrap;
	m_eState = EHumanState::ES_MANTRAP;
	Shake();
	InTrap();
}

void AHuman::SetSlippingToBanana(float fTime, AActor* pObjectBanana)
{
	if (m_pBananaStruct)
	{
		m_pBananaStruct->m_fTotatlTimeSlipping += fTime;
		m_eState = EHumanState::ES_SLIDEBANANA;
		return;
	}
	m_pBananaStruct = new FBananaStruct(fTime, GetControlRotation().Vector(), pObjectBanana);
	m_eState = EHumanState::ES_SLIDEBANANA;
}

void AHuman::SelectInventoryItem(UInventory::ESlots NumSlot)
{
	if (m_eHandsState != EHandsState::HS_EMPTY && m_eHandsState != EHandsState::HS_HOLD)
	{
		return;
	}
	UInventory* pInventory = GetInventory();
	if (NumSlot == pInventory->GetSelectSlot())
	{
		pInventory->SelectSlot(NumSlot);
	}
	else if (pInventory->GetObjectBySlot(NumSlot))
	{
		m_eNewSelectSlot = NumSlot;
		SetHandsState(EHandsState::HS_START_CHANGE);
	}
}

// Puts the item down on the place the player looks at.
void AHuman::ThrowInventoryItem(AFlatActor* pTarget)
{
	if (!pTarget)
	{
		return;
	}
	pTarget->SetActorRotation(FRotator(0.0f, pTarget->GetActorRotation().Yaw, 0.0f));
	Cast<UPrimitiveComponent>(pTarget->GetRootComponent())->UpdateBounds();
	Cast<UPrimitiveComponent>(pTarget->GetRootComponent())->SetPhysicsLinearVelocity(FVector::ZeroVector);
	const FVector vStart = Camera->GetComponentLocation();
	FRotator rView = Controller->GetControlRotation();
	if (rView.Pitch > 180.0f && rView.Pitch < 300.0f)
	{
		rView.Pitch = 300.0f;
	}
	FHitResult Hit;
	FVector vOrigin;
	FVector vExtent;
	pTarget->GetActorBounds(true, vOrigin, vExtent);
	vOrigin -= pTarget->GetTargetLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(pTarget);
	Params.AddIgnoredActor(this);
	FVector vLocation;
	bool bPlaced = false;
	if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rView.Vector() * ActiveDistance, ECC_PhysicsBody, Params))
	{
		if ((Hit.ImpactNormal | FVector::UpVector) > 0.75f)
		{
			vLocation = Hit.ImpactPoint - vOrigin + FVector(0.0f, 0.0f, (Hit.ImpactNormal.Z > 0.0f ? 1.0f : -1.0f) * vExtent.Z) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
		else if (FMath::Abs(Hit.ImpactNormal | FVector::RightVector) > 0.75f)
		{
			vLocation = Hit.ImpactPoint - vOrigin + FVector(0.0f, (Hit.ImpactNormal.Y > 0.0f ? 1.0f : -1.0f) * vExtent.Y, 0.0f) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
		else if (FMath::Abs(Hit.ImpactNormal | FVector::ForwardVector) > 0.75f)
		{
			vLocation = Hit.ImpactPoint - vOrigin + FVector((Hit.ImpactNormal.X > 0.0f ? 1.0f : -1.0f) * vExtent.X, 0.0f, 0.0f) + FVector(0.0f, 0.0f, 1.0f);
			bPlaced = true;
		}
	}
	if (!bPlaced)
	{
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rView.Vector() * PassiveDistance, ECC_PhysicsBody, Params))
		{
			vLocation = Hit.Location - rView.Vector() - pTarget->GetPrimitiveComponent()->Bounds.GetBox().GetExtent().Size2D();
		}
		else
		{
			vLocation = vStart + rView.Vector() * PassiveDistance;
		}
	}
	pTarget->SetActorLocation(vLocation);
	pTarget->FlatComponent->SetDefferedMode(EFlatMode::FM_Free, 0.05f);
}

void AHuman::PutObjectInHandle(AFlatActor* pObject)
{
	m_pMemDragObject = pObject;
	SetHandsState(GetInventory()->GetCurrentObject() ? EHandsState::HS_START_CHANGE : EHandsState::HS_START_DRAG);
}

AFlatActor* AHuman::GetHoldingItem()
{
	return GetInventory()->GetCurrentObject();
}

FVector AHuman::GetCameraPosition() const
{
	return Camera->GetComponentLocation();
}

FRotator AHuman::GetCameraRotation() const
{
	return Controller->GetControlRotation();
}

void AHuman::SetSpeed(ESpeedCharacter Speed)
{
	m_eSpeed = Speed;
	switch (Speed)
	{
	case ESpeedCharacter::WALK:
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fWalkSpeed * 0.33333334f : m_fWalkSpeed;
		break;
	case ESpeedCharacter::RUN:
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fRunSpeed * 0.33333334f : m_fRunSpeed;
		break;
	default:
		break;
	}
}

void AHuman::SetGlue(bool bGlue)
{
	m_bGlue = bGlue;
	SetSpeed(m_eSpeed);
}

void AHuman::SetHandsDropped(bool bDropped)
{
	m_bHandsDrop = bDropped;
}

bool AHuman::IsPutFootPrintsFlour() const
{
	return m_pFlour && m_pFlour->IsPutFootPrints();
}

void AHuman::SetFlour(AFlour* pFlour)
{
	if (m_pFlour)
	{
		m_pFlour->ResetPutFootPrint();
	}
	m_pFlour = pFlour;
}

void AHuman::NeighborOverlapDoor(ADoor* pDoor)
{
	m_FearParams.m_pOverlapDoor = pDoor;
}

void AHuman::SetEvade(bool Evade)
{
	m_bEvade = Evade;
}

void AHuman::SetDoubleJump(bool DoubleJump)
{
	m_bDoubleJump = DoubleJump;
}

void AHuman::SetInvisibility(bool Invisibility)
{
	m_bInvisibility = Invisibility;
}

void AHuman::SetPowerThrow(bool PowerThrow)
{
	m_bPowerThrow = PowerThrow;
}

void AHuman::SetEmission(bool Emission)
{
	m_bEmission = Emission;
}

void AHuman::OverlapLadder(ALadder* Ladder)
{
	m_pLadder = Ladder;
	m_eState = Ladder ? EHumanState::ES_LADDER : EHumanState::ES_NORMAL;
}

void AHuman::SetTeleport(ATeleportScene* pTeleportScene)
{
	m_pTeleportScene = pTeleportScene;
}

void AHuman::FearOvercome(const FName& Scene)
{
	m_FearOvercome.AddUnique(Scene);
}

void AHuman::Cupboard(ACupboard* pCupboard)
{
	m_eState = EHumanState::ES_CUPBOARD;
	cupboard.pCupboard = pCupboard;
	cupboard.state = FCupboard::ES_TO_CENTER;
	cupboard.tgrLocation = pCupboard->GetPosHidePoint();
	GetCharacterMovement()->Deactivate();
	if (m_pSosed)
	{
		m_pSosed->NotifyHumanHide(pCupboard);
	}
	m_bHandsDrop = true;
}

void AHuman::UnderBed(ABed* pBed)
{
	if (!pBed)
	{
		return;
	}
	m_UnderBedStruct.m_pBed = pBed;
	m_UnderBedStruct.m_eState = FUnderBed::IN_DOWN;
	m_UnderBedStruct.m_fAlpha = 0.0f;
	m_UnderBedStruct.m_vEnd = GetActorLocation();
	m_UnderBedStruct.m_vStart = m_UnderBedStruct.m_vEnd;
	m_UnderBedStruct.m_vEnd.Z = pBed->GetCharacterPointPos().Z;
	m_eState = EHumanState::ES_UNDERBED;
	GetCharacterMovement()->Deactivate();
	if (m_pSosed)
	{
		m_pSosed->NotifyHumanHide(pBed);
	}
}

void AHuman::Die()
{
	m_eState = EHumanState::ES_DEATH;
	death.state = FDeath::ES_DONE;
	UGameplayStatics::PlaySound2D(GetWorld(), DieSound);
}

void AHuman::Die(const FVector& deathReason)
{
	switch (m_eState)
	{
	case EHumanState::ES_NORMAL:
	case EHumanState::ES_MANTRAP:
	case EHumanState::ES_CUPBOARD:
	case EHumanState::ES_PEEP:
	case EHumanState::ES_WINDOW:
	case EHumanState::ES_UNDERBED:
		break;
	default:
		return;
	}
	if (m_eState == EHumanState::ES_PEEP)
	{
		Camera->SetRelativeLocation(peep.srcLocation);
		WidgetKeyHole(0.0f, false);
	}
	if (m_bEvade && m_EvadeParams.m_fTimerEscape < 0.0f && m_eState != EHumanState::ES_MANTRAP && m_eState != EHumanState::ES_CUPBOARD && m_eState != EHumanState::ES_UNDERBED)
	{
		// the player still has a chance to break free
		m_EvadeParams.m_fTimerWaitTimeCatch = m_EvadeParams.m_fWaitTimeCatch;
		m_eState = EHumanState::ES_EVADE;
		InTrap();
	}
	else
	{
		m_eState = EHumanState::ES_DEATH;
		death.m_fYawStart = GetActorRotation().Yaw;
		death.m_fYawEnd = (deathReason - Camera->GetComponentLocation()).GetSafeNormal().Rotation().Yaw;
		death.m_fAlpha = 0.0f;
		death.state = FDeath::ES_ROTATE;
		if (death.m_fYawStart < 0.0f)
		{
			death.m_fYawStart += 360.0f;
		}
		if (death.m_fYawEnd < 0.0f)
		{
			death.m_fYawEnd += 360.0f;
		}
		UGameplayStatics::PlaySound2D(GetWorld(), DieSound);
	}
	GetCharacterMovement()->Deactivate();
}

bool AHuman::IsDied()
{
	return m_eState == EHumanState::ES_DEATH && death.state == FDeath::ES_DONE;
}

void AHuman::Refresh()
{
	GetCharacterMovement()->Activate();
	SetSpeed(ESpeedCharacter::WALK);
	if (mantrap.m_pTrap)
	{
		mantrap.m_pTrap->SetGrabObject(nullptr);
		mantrap.m_pTrap = nullptr;
		Jump();
	}
	for (TObjectIterator<APlayerStart> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			TeleportTo(it->GetActorLocation(), it->GetActorRotation());
			Controller->SetControlRotation(it->GetActorRotation());
			break;
		}
	}
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Fear")), 0.0f);
	AudioComponent1->SetVolumeMultiplier(0.0f);
	AudioComponent2->SetVolumeMultiplier(0.0f);
	AudioComponent3->SetVolumeMultiplier(0.0f);
	ResetState();
	Cast<APlayerController>(Controller)->SetViewTarget(this);
	camera.state = FCamera::ES_NONE;
	runButton = false;
	postMode.done = true;
	postMode.mode = FPostMode::EM_DEFAULT;
	GetCapsuleComponent()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
	move.lastLocation = GetActorLocation();
	move.stepDistance = 0.0f;
	OnRefreshGameData();
}

void AHuman::ResetState()
{
	m_eState = EHumanState::ES_NORMAL;
	m_bHandsDrop = false;
	runButton = false;
	BaseEyeHeight = srcBaseEyeHeight;
	GetCharacterMovement()->Activate();
	UCursor::GetInstance()->Show();
	UnCrouch();
	m_FearParams.m_bEnable = true;
	for (int32 i = 0; i < 3; i++)
	{
		SetFixCamera(false, i, 0.0f);
	}
}

ACupboard* AHuman::GetCupboard()
{
	return cupboard.pCupboard;
}

AFlatActor* AHuman::GetHideObject()
{
	if (m_eState == EHumanState::ES_CUPBOARD)
	{
		return cupboard.pCupboard;
	}
	if (m_eState == EHumanState::ES_UNDERBED)
	{
		return m_UnderBedStruct.m_pBed;
	}
	return nullptr;
}

bool AHuman::IsCrossPoint(const FVector& point)
{
	return (GetActorLocation() - point).Size2D() <= GetCapsuleComponent()->GetScaledCapsuleRadius() &&
		FMath::Abs(GetActorLocation().Z - point.Z) <= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

bool AHuman::IsCrossPoint(APoint* pPoint)
{
	return IsCrossPoint(pPoint->GetActorLocation());
}

// The game has these two effects only as numbers; nothing reads them.
void AHuman::Tomate(ATomato* pTomato)
{
	postMode.mode = FPostMode::EM_TOMATO;
	postMode.done = false;
	postMode.time = 3.0f;
	postMode.trgGamma = FVector(1.0f, 0.7f, 0.7f);
	postMode.trgScale = 0.25f;
}

void AHuman::Bucket(float time)
{
	postMode.mode = FPostMode::EM_BUCKET;
	postMode.done = false;
	postMode.time = time;
	postMode.trgGamma = FVector(1.0f, 1.0f, 1.0f);
	postMode.trgScale = 0.25f;
}

void AHuman::Stun(float time)
{
	if (m_eState == EHumanState::ES_NORMAL)
	{
		stunTimer = time;
		m_eState = EHumanState::ES_STUN;
	}
}

bool AHuman::IsPointInScreen(const FVector& location, AActor* pIgnoredActor)
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (pIgnoredActor)
	{
		Params.AddIgnoredActor(pIgnoredActor);
	}
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, location, Camera->GetComponentLocation(), ECC_GameTraceChannel4, Params))
	{
		return false;
	}
	FVector2D ScreenLocation;
	return Cast<APlayerController>(Controller)->ProjectWorldLocationToScreen(location, ScreenLocation) &&
		ScreenLocation.X >= 0.0f && ScreenLocation.X < ScreenGetSizeX() &&
		ScreenLocation.Y >= 0.0f && ScreenLocation.Y < ScreenGetSizeY();
}

void AHuman::Peep(ADoor* pDoor)
{
	if (peep.state == FPeep::ES_NONE)
	{
		peep.srcLocation = Camera->GetRelativeTransform().GetLocation();
		peep.srcRotation = Controller->GetControlRotation();
	}
	peep.pDoor = pDoor;
	peep.state = FPeep::ES_DOWN;
	peep.front = pDoor->IsOpeningSide(GetActorLocation());
	GetCharacterMovement()->Deactivate();
	m_eState = EHumanState::ES_PEEP;
}

void AHuman::Unpeep(bool fast)
{
	if (fast)
	{
		peep.state = FPeep::ES_EXTREME_UP;
		peep.upStart = Camera->GetComponentLocation();
		WidgetKeyHole(0.0f, false);
		UCursor::GetInstance()->Show();
	}
	else if (peep.state == FPeep::ES_DONE || peep.state == FPeep::ES_FORWARD)
	{
		peep.state = FPeep::ES_BACK;
	}
	else if (peep.state == FPeep::ES_DOWN)
	{
		peep.state = FPeep::ES_UP;
	}
}

// Climbs through the broken part of the window that is closest.
void AHuman::Window(AWindow* pWindow)
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	int32 nIndex = -1;
	float fMinDistance = 0.0f;
	for (int32 i = 0; i < pWindow->GetGlassesCount(); i++)
	{
		if (pWindow->GetCrashed(i))
		{
			pWindow->GetGlass(i)->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			const FVector vEnd = Camera->GetComponentLocation() + Controller->GetControlRotation().Vector() * PassiveDistance;
			if (pWindow->GetGlass(i)->LineTraceComponent(Hit, Camera->GetComponentLocation(), vEnd, Params))
			{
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
	if (nIndex < 0)
	{
		return;
	}
	window.frontDir = (pWindow->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector();
	if (((GetActorLocation() - pWindow->GetCenter()).GetSafeNormal() | window.frontDir) < 0.0f)
	{
		window.frontDir = -window.frontDir;
	}
	m_eState = EHumanState::ES_WINDOW;
	window.state = FWindow::ES_TO_LINE;
	window.pWindow = pWindow;
	window.center = pWindow->GetGlass(nIndex)->Bounds.GetBox().GetCenter() + window.frontDir * 10.0f;
	window.distance = GetCapsuleComponent()->GetScaledCapsuleRadius();
	const FVector vStart = window.center - window.frontDir * 100.0f;
	FHitResult FloorHit;
	const bool bFloor = GetWorld()->LineTraceSingleByChannel(FloorHit, vStart, vStart - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody);
	window.floorZ = bFloor ? FloorHit.ImpactPoint.Z : vStart.Z;
	window.srcLocation = GetActorLocation();
	window.srcRotation = Controller->GetControlRotation();
	window.alpha = 0.0f;
	window.tmpDistance = (GetActorLocation() - window.srcLocation).Size();
	GetCharacterMovement()->Deactivate();
}

void AHuman::SetFearEnabled(bool _fearEnabled)
{
	m_FearParams.m_bEnable = _fearEnabled;
}

// How much of the player can be seen from a point: 0.16 for each of 6 body points.
float AHuman::CalcVisibled(const FVector& fromPoint, const FVector& direction, float distance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors, bool targetView)
{
	float fVisibled = 0.0f;
	switch (m_eState)
	{
	case EHumanState::ES_NORMAL:
	case EHumanState::ES_MANTRAP:
	case EHumanState::ES_SLIDEBANANA:
	case EHumanState::ES_PEEP:
	case EHumanState::ES_WINDOW:
		break;
	default:
		return 0.0f;
	}
	if (ALogicVolume::Check(EVolumeType::VT_NoVisible, GetActorLocation()))
	{
		return 0.0f;
	}
	const FVector vDirection = (fromPoint - GetActorLocation()).GetSafeNormal();
	const FVector vSide = FVector(0.0f, 0.0f, 1.0f) ^ vDirection;
	FVector Points[6];
	Points[0] = GetActorLocation() - vSide * GetCapsuleComponent()->GetScaledCapsuleRadius() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	Points[1] = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	Points[2] = GetActorLocation() + vSide * GetCapsuleComponent()->GetScaledCapsuleRadius() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	Points[3] = GetActorLocation() - vSide * GetCapsuleComponent()->GetScaledCapsuleRadius();
	Points[4] = GetActorLocation();
	Points[5] = GetActorLocation() + vSide * GetCapsuleComponent()->GetScaledCapsuleRadius();
	TArray<AActor*> IgnoredActors = *pIgnoredActors;
	IgnoredActors.AddUnique(this);
	for (int32 i = 0; i < 6; i++)
	{
		const bool bVisibled = targetView ?
			UFlatStatics::CalcVisibled(GetWorld(), Points[i], fromPoint, distance, &IgnoredActors) :
			UFlatStatics::CalcVisibled(GetWorld(), Points[i], fromPoint, direction, distance, maxAngleWidth, maxAngleHeight, &IgnoredActors);
		if (bVisibled)
		{
			fVisibled += 0.16f;
		}
	}
	return fVisibled;
}

float AHuman::CalcVisibled(const FVector& fromPoint, float distance, TArray<AActor*>* pIgnoredActors)
{
	return CalcVisibled(fromPoint, FVector::ZeroVector, distance, 0.0f, 0.0f, pIgnoredActors, true);
}

float AHuman::CalcVisibled(const FVector& fromPoint, const FVector& direction, float distance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors)
{
	return CalcVisibled(fromPoint, direction, distance, maxAngleWidth, maxAngleHeight, pIgnoredActors, false);
}

APlayerController* AHuman::GetPlayerController()
{
	return Cast<APlayerController>(Controller);
}

void AHuman::SetFixCamera(bool enable, int32 index, float delta)
{
	fixCamera[index] = enable;
	if (enable)
	{
		fixCurCamera[index] = Controller->GetControlRotation().Euler()[index];
		fixCameraDelta[index] = delta;
	}
}

AHuman* AHuman::FindHuman()
{
	if (!m_pThis)
	{
		for (TObjectIterator<AHuman> it; it; ++it)
		{
			if (*it && it->IsActorInitialized() && !it->GetName().Contains("_C"))
			{
				m_pThis = *it;
			}
		}
	}
	return m_pThis;
}

bool AHuman::IsHome() const
{
	return Home && Home->OverlapComponent(GetActorLocation(), GetActorRotation().Quaternion(), GetCapsuleComponent()->GetCollisionShape());
}

UInventory* AHuman::GetInventory()
{
	for (TObjectIterator<UInventory> it; it; ++it)
	{
		if (it->GetHuman() == this)
		{
			return *it;
		}
	}
	return nullptr;
}

AFlatActor* AHuman::GetDragObject() const
{
	switch (m_eHandsState)
	{
	case EHandsState::HS_START_DRAG:
		return m_pMemDragObject;
	case EHandsState::HS_WAIT_CHANGE:
		return const_cast<AHuman*>(this)->GetInventory()->GetCurrentObject();
	default:
		return nullptr;
	}
}

EHandsState AHuman::GetHandsState() const
{
	return m_eHandsState;
}

void AHuman::SetHandsState(EHandsState NewState)
{
	if (m_eHandsState == NewState)
	{
		return;
	}
	const EHandsState OldState = m_eHandsState;
	m_eHandsState = NewState;
	ChangeHandsState(OldState, m_eHandsState);
	UInventory* pInventory = GetInventory();
	switch (m_eHandsState)
	{
	case EHandsState::HS_EMPTY:
		if (m_eNewSelectSlot != UInventory::ESlots::NOT_FREE_SLOT &&
			(OldState == EHandsState::HS_THROW || OldState == EHandsState::HS_WAIT_CHANGE || OldState == EHandsState::HS_FAST_THROW))
		{
			SelectInventoryItem(m_eNewSelectSlot);
		}
		break;
	case EHandsState::HS_CATCH:
		if (pInventory->AddObject(m_pMemDragObject))
		{
			SetHandsState(EHandsState::HS_HOLD);
			m_pMemDragObject->Grab(this);
		}
		m_pMemDragObject = nullptr;
		break;
	case EHandsState::HS_THROW:
	{
		UInventory::ESlots eNextSlot;
		AFlatActor* pItem = pInventory->RemoveSelectObject(false, &eNextSlot);
		if (pItem)
		{
			pItem->Throw(this);
			if (gui.dropHoldTime > 0.2f)
			{
				FRotator rView = Controller->GetControlRotation();
				rView.Pitch += 5.0f;
				const FVector vDirection = rView.Vector().GetSafeNormal();
				const FVector vLocation = Camera->GetComponentLocation() + vDirection * GetCapsuleComponent()->GetScaledCapsuleRadius();
				pItem->GetPrimitiveComponent()->SetPhysicsLinearVelocity(FVector::ZeroVector);
				pItem->SetActorLocation(vLocation);
				pItem->exData.m_pThrowCharacter = this;
				pItem->exData.DropLocation = GetActorLocation();
				pItem->exData.m_fWaitCheckFly = pItem->exData.WAIT_CHECK_FLY;
				float fPower = m_fThrowPower;
				if (m_bPowerThrow && m_PowerThrowParams.m_fTimerWait <= 0.0f)
				{
					pItem->exData.m_bPowerThrow = true;
					fPower *= m_PowerThrowParams.m_nPower;
				}
				pItem->FlatComponent->SetDefferedVelocity(vDirection * fPower, 0.05f);
				pItem->FlatComponent->SetDefferedMode(EFlatMode::FM_Free, 0.05f);
				AChildPapep* pPaper = Cast<AChildPapep>(pItem);
				if (pPaper && pPaper->bAircraft)
				{
					pItem->SetActorRotation(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f));
				}
				else
				{
					pItem->FlatComponent->SetDefferedAngularVelocity(FVector(RandFloat(-1.0f, 1.0f), RandFloat(-1.0f, 1.0f), RandFloat(-1.0f, 1.0f)).GetSafeNormal() * 100.0f, 0.05f);
				}
			}
			else
			{
				ThrowInventoryItem(pItem);
			}
		}
		if (eNextSlot != UInventory::ESlots::NOT_FREE_SLOT)
		{
			m_eNewSelectSlot = eNextSlot;
		}
		break;
	}
	case EHandsState::HS_CHANGE:
		if (m_pMemDragObject)
		{
			SetHandsState(EHandsState::HS_START_DRAG);
		}
		else
		{
			pInventory->SelectSlot(m_eNewSelectSlot);
			m_eNewSelectSlot = UInventory::ESlots::NOT_FREE_SLOT;
			SetHandsState(EHandsState::HS_WAIT_CHANGE);
		}
		break;
	case EHandsState::HS_END_CHANGE:
		SetHandsState(pInventory->GetCurrentObject() ? EHandsState::HS_HOLD : EHandsState::HS_EMPTY);
		break;
	case EHandsState::HS_APPLY:
	case EHandsState::HS_FAST_THROW:
		pInventory->RemoveSelectObject(true, &m_eNewSelectSlot);
		break;
	default:
		break;
	}
}

// Finds the item the player looks at. withHold = items that can only be looked at count too.
bool AHuman::CastForFlat(FHitResult& hitResult, bool withHold)
{
	const FVector vStart = Camera->GetComponentLocation();
	const FVector vDirection = Controller->GetControlRotation().Vector();
	const FVector vEnd = vStart + vDirection * ActiveDistance;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (m_pSosed)
	{
		Params.AddIgnoredActor(m_pSosed);
	}
	AFlatActor* pItem = GetInventory()->GetCurrentObject();
	if (pItem)
	{
		Params.AddIgnoredActor(pItem);
	}
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByChannel(Hits, vStart, vEnd, ECC_PhysicsBody, Params);
	for (int32 i = 0; i < Hits.Num(); i++)
	{
		AActor* pActor = Hits[i].GetActor();
		if (!pActor)
		{
			return false;
		}
		if (pActor->IsA<APhysicsVolume>())
		{
			continue;
		}
		AFlatActor* pObject = Cast<AFlatActor>(pActor);
		if (!pObject || (!withHold && pObject->FlatComponent->Mode == EFlatMode::FM_Hold))
		{
			return false;
		}
		hitResult = Hits[i];
		return true;
	}
	return false;
}

void AHuman::Shake()
{
	camera.state = FCamera::ES_SHAKE;
	camera.amplitude = 8.0f;
	camera.srcRotation = Controller->GetControlRotation();
}

void AHuman::InputFrontEnd()
{
	blockForward = false;
}

void AHuman::InputMoveFront(float val)
{
	if (FMath::Abs(val) > 0.0f)
	{
		m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	}
	if (m_eState == EHumanState::ES_NORMAL)
	{
		if (!blockForward || val < 0.0f)
		{
			AddMovementInput(GetControlRotation().Vector(), val, true);
		}
	}
	else if (m_eState == EHumanState::ES_CUPBOARD)
	{
		if (cupboard.state == FCupboard::ES_INNER)
		{
			cupboard.inputMovement += GetControlRotation().Vector() * val;
		}
	}
	else if (m_eState == EHumanState::ES_LADDER && FMath::Abs(val) > 0.0f)
	{
		ladder.input = val;
		m_pLadder->SetMovementFrontValue(val, this);
	}
}

void AHuman::InputMoveRight(float val)
{
	if (FMath::Abs(val) > 0.0f)
	{
		m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	}
	if (m_eState == EHumanState::ES_NORMAL)
	{
		AddMovementInput((GetControlRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector(), val, true);
	}
	else if (m_eState == EHumanState::ES_CUPBOARD)
	{
		if (cupboard.state == FCupboard::ES_INNER)
		{
			cupboard.inputMovement += (GetControlRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector() * val;
		}
	}
	else if (m_eState == EHumanState::ES_SLIDEBANANA && FMath::Abs(val) > 0.0f)
	{
		m_pBananaStruct->m_pObjectBanana->Destroy();
		delete m_pBananaStruct;
		m_pBananaStruct = nullptr;
		m_eState = EHumanState::ES_NORMAL;
		EventSlippingOnBanana();
	}
	else if (m_eState == EHumanState::ES_LADDER && FMath::Abs(val) > 0.0f)
	{
		ladder.input = val;
		m_pLadder->SetMovementRightValue(val, this);
	}
}

void AHuman::InputTurnX(float x)
{
	if (FMath::Abs(x) > 0.0f)
	{
		m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	}
	m_EmissionParams.m_fSensivityValue = (FMath::Abs(x) + m_EmissionParams.m_fSensivityValue) * 2.0f / 3.0f;
	if (m_eState == EHumanState::ES_NORMAL || m_eState == EHumanState::ES_MANTRAP || m_eState == EHumanState::ES_CUPBOARD ||
		m_eState == EHumanState::ES_LADDER || m_eState == EHumanState::ES_EVADE || m_eState == EHumanState::ES_UNDERBED ||
		(m_eState == EHumanState::ES_PEEP && peep.state == FPeep::ES_DONE))
	{
		AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		Cast<APlayerController>(Controller)->AddYawInput(x * pGameMode->GetSensivityMouse());
	}
}

void AHuman::InputTurnY(float y)
{
	if (FMath::Abs(y) > 0.0f)
	{
		m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	}
	if (m_eState == EHumanState::ES_NORMAL || m_eState == EHumanState::ES_MANTRAP || m_eState == EHumanState::ES_CUPBOARD ||
		m_eState == EHumanState::ES_LADDER || m_eState == EHumanState::ES_EVADE ||
		(m_eState == EHumanState::ES_PEEP && peep.state == FPeep::ES_DONE))
	{
		AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		y *= pGameMode->GetSensivityMouse();
		if (pGameMode->IsInvertMouseY())
		{
			y = -y;
		}
		Cast<APlayerController>(Controller)->AddPitchInput(y);
	}
}

void AHuman::InputJump()
{
	switch (m_eState)
	{
	case EHumanState::ES_NORMAL:
	{
		if (m_bGlue)
		{
			break;
		}
		if (!GetCharacterMovement()->IsFalling())
		{
			// a broken window in front of the player
			const FCollisionShape Shape = FCollisionShape::MakeBox(FVector(100.0f, 200.0f, 100.0f));
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			TArray<FOverlapResult> Overlaps;
			if (GetWorld()->OverlapMultiByChannel(Overlaps, Camera->GetComponentLocation() + Controller->GetControlRotation().Vector() * 50.0f, Controller->GetControlRotation().Quaternion(), ECC_GameTraceChannel2, Shape, Params))
			{
				for (int32 i = 0; i < Overlaps.Num(); i++)
				{
					if (Overlaps[i].GetActor())
					{
						AWindow* pWindow = Cast<AWindow>(Overlaps[i].GetActor());
						if (pWindow && !pWindow->bBoarded)
						{
							Window(pWindow);
							break;
						}
					}
				}
			}
		}
		if (bIsCrouched)
		{
			UnCrouch();
			bIsCrouched = false;
		}
		if (JumpMaxCount == 2)
		{
			JumpMaxCount = 1;
		}
		if (CanJump())
		{
			Jump();
			m_DoubleJumpParams.m_bDoubleJump = false;
		}
		else if (m_bDoubleJump && !m_DoubleJumpParams.m_bDoubleJump)
		{
			m_DoubleJumpParams.m_bDoubleJump = true;
			JumpMaxCount = 2;
			Jump();
			OnDoubleJump();
		}
		break;
	}
	case EHumanState::ES_MANTRAP:
	{
		mantrap.m_CountClicksSpaces.Add(GetWorld()->GetRealTimeSeconds());
		if (mantrap.m_CountClicksSpaces.Num() > 15)
		{
			mantrap.m_CountClicksSpaces.RemoveAt(0);
		}
		if (mantrap.m_CountClicksSpaces.Num() >= 4)
		{
			for (int32 i = 0; i < mantrap.m_CountClicksSpaces.Num() - 4; i++)
			{
				if (mantrap.m_CountClicksSpaces[i + 3] - mantrap.m_CountClicksSpaces[i] <= 4.0f)
				{
					mantrap.m_CountClicksSpaces.SetNum(0);
					mantrap.m_pTrap = nullptr;
					m_eState = EHumanState::ES_NORMAL;
					SetSpeed(ESpeedCharacter::WALK);
					OutTrap();
					return;
				}
			}
		}
		break;
	}
	case EHumanState::ES_LADDER:
		m_pLadder->Jump(this);
		break;
	case EHumanState::ES_EVADE:
	{
		m_EvadeParams.m_CountClicks.Add(GetWorld()->GetRealTimeSeconds());
		if (m_EvadeParams.m_CountClicks.Num() >= m_EvadeParams.m_nCountPress)
		{
			if (m_EvadeParams.m_CountClicks.Last() - m_EvadeParams.m_CountClicks[0] <= m_EvadeParams.m_fTimePress)
			{
				// breaks free and the neighbor falls down
				m_EvadeParams.m_CountClicks.Empty();
				m_EvadeParams.m_fTimerEscape = m_EvadeParams.m_fTimeEscape;
				m_eState = EHumanState::ES_NORMAL;
				SetSpeed(ESpeedCharacter::WALK);
				OutTrap();
				m_pSosed->Fall();
				ResetState();
			}
			else
			{
				m_EvadeParams.m_CountClicks.RemoveAt(0);
			}
		}
		break;
	}
	default:
		if (!m_bGlue && GetMovementComponent()->IsCrouching() && GetCharacterMovement()->MovementMode == MOVE_Walking)
		{
			GetCharacterMovement()->AddImpulse(FVector(0.0f, 0.0f, 50000.0f), false);
			GetCharacterMovement()->SetMovementMode(MOVE_Falling);
		}
		break;
	}
}

void AHuman::InputActionStart()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	m_fTimerHoldAction = 0.0f;
}

void AHuman::InputActionEnd()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	if (m_eState == EHumanState::ES_CUPBOARD)
	{
		cupboard.pCupboard->SetDoorState(EDoorState::DS_OPENING);
		cupboard.state = FCupboard::ES_OUT;
		cupboard.tgrLocation = cupboard.pCupboard->GetActorLocation() + (cupboard.pCupboard->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector() * 150.0f;
		cupboard.tgrLocation.Z = GetActorLocation().Z;
	}
	else if (m_eState == EHumanState::ES_PEEP)
	{
		Unpeep(false);
	}
	else if (m_eState == EHumanState::ES_UNDERBED && m_UnderBedStruct.m_eState == FUnderBed::HIDE)
	{
		m_UnderBedStruct.m_eState = FUnderBed::RESEARCH;
	}
	else
	{
		FHitResult Hit;
		if (CastForFlat(Hit, false))
		{
			AFlatActor* pObject = Cast<AFlatActor>(Hit.GetActor());
			if (pObject && m_fTimerHoldAction >= 0.0f && m_fTimerHoldAction <= 0.2f)
			{
				pObject->OnAction(this, Hit.GetComponent());
				pObject->OnActionComponent();
			}
		}
	}
	m_fTimerHoldAction = ACTION_NOT_HELD;
}

void AHuman::InputDropStart()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	if (m_eHandsState == EHandsState::HS_HOLD)
	{
		gui.dropHoldTime = 0.0f;
		SetHandsState(EHandsState::HS_SWEEP);
		if (m_bPowerThrow)
		{
			m_PowerThrowParams.m_fTimerWait = m_PowerThrowParams.m_fTimeWait;
			m_PowerThrowParams.m_bShowEffect = false;
		}
	}
}

void AHuman::InputDropEnd()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	m_PowerThrowParams.m_bShowEffect = true;
	if (m_eHandsState == EHandsState::HS_SWEEP)
	{
		SetHandsState(EHandsState::HS_START_THROW);
	}
}

void AHuman::InputApplyStart()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	UInventory* pInventory = GetInventory();
	if (!pInventory->GetCurrentObject())
	{
		return;
	}
	AFlatActor* pItem = pInventory->GetCurrentObject();
	if (pItem->GetApplyComponent())
	{
		FHitResult Hit;
		CastForFlat(Hit, true);
		AFlatActor* pTarget = Cast<AFlatActor>(Hit.GetActor());
		bool bApplied = false;
		if (pItem->GetApplyComponent()->MakeApply(this, pTarget, Hit.GetComponent()))
		{
			SetHandsState(EHandsState::HS_APPLY);
			bApplied = true;
		}
		pItem->OnActionApply(Hit.GetActor());
		if (bApplied)
		{
			return;
		}
	}
	UInteractiveComponent* pInteractive = pItem->GetInteractiveComponent();
	if (pInteractive)
	{
		pInteractive->SetInteract(this, pInteractive->Type == EInteractiveType::IT_PressOnly ? true : !pInteractive->bInteract);
	}
}

void AHuman::InputApplyEnd()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	AFlatActor* pItem = GetInventory()->GetCurrentObject();
	if (pItem && pItem->GetInteractiveComponent() && pItem->GetInteractiveComponent()->Type == EInteractiveType::IT_PressOnly)
	{
		pItem->GetInteractiveComponent()->SetInteract(this, false);
	}
}

void AHuman::InputSlot1()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	SelectInventoryItem(UInventory::ESlots::SLOT1);
}

void AHuman::InputSlot2()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	SelectInventoryItem(UInventory::ESlots::SLOT2);
}

void AHuman::InputSlot3()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	SelectInventoryItem(UInventory::ESlots::SLOT3);
}

void AHuman::InputSlot4()
{
	m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	SelectInventoryItem(UInventory::ESlots::SLOT4);
}

void AHuman::InputRunStart()
{
	if (GetMovementComponent()->IsCrouching())
	{
		UnCrouch();
	}
	if (!GetMovementComponent()->IsFalling())
	{
		runButton = true;
	}
}

void AHuman::InputRunEnd()
{
	runButton = false;
}

void AHuman::InputCrouch()
{
	if (m_eState != EHumanState::ES_NORMAL)
	{
		return;
	}
	if (!GetMovementComponent()->IsCrouching())
	{
		Crouch();
	}
	else
	{
		UnCrouch();
	}
}
