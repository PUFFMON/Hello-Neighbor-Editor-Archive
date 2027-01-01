#include "HelloNeighborReborn.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlashlightComponent.h"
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
#include "Net/UnrealNetwork.h"

TWeakObjectPtr<AHuman> AHuman::m_pThis;

static bool bSaveKeyDown = false;
static bool bLoadKeyDown = false;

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
	if (m_pThis.Get() == this) m_pThis.Reset();
}

void AHuman::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (m_pThis.Get() == this) m_pThis.Reset();
	bSaveKeyDown = bLoadKeyDown = false;
	Super::EndPlay(EndPlayReason);
}

bool AHuman::IsDead()
{
	return m_nHideState == 4 && m_nCaughtState == 2;
}

void AHuman::BeginPlay()
{
	m_pThis = this;
	Super::BeginPlay();
	AudioComponent1->SetSound(SosedNearSound1);
	AudioComponent1->Play();
	AudioComponent2->SetSound(SosedNearSound2);
	AudioComponent2->Play();
	AudioComponent3->SetSound(SosedNearSound3);
	AudioComponent3->Play();
	m_pSosed = ASosed::FindSosed();
	PostProcessFearDynamic = UMaterialInstanceDynamic::Create(FearParams.PostProcessMaterial, NULL);
	for (TGameObjectIterator<APostProcessVolume> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			It->AddOrUpdateBlendable(PostProcessFearDynamic, 1.0f);
		}
	}
	m_pHUD = Cast<AGameplayHUD>(UGameplayStatics::GetPlayerController(this, 0)->GetHUD());
	if (m_pHUD) m_pHUD->m_pInventory->Hide();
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

AHuman::AHuman()
	: m_fWalkSpeed(460.0f)
	, m_fRunSpeed(805.0f)
	, m_fPowerThrow(800.0f)
	, m_pTrap(nullptr)
{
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
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetMesh(), FName(TEXT("Skt_Head")));
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->AttachToComponent(SpringArm, FAttachmentTransformRules::KeepRelativeTransform);
	FlashlightComponent = CreateDefaultSubobject<UFlashlightComponent>(TEXT("FlashlightComponent"));
	FlashlightComponent->AttachToComponent(Camera, FAttachmentTransformRules::KeepRelativeTransform);
	FlashlightComponent->SetVisibility(false);
}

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
	FearParams.m_bFear = bFear;
}

void AHuman::SetSpeed(uint8 nSpeed)
{
	m_nSpeed = nSpeed;
	if (nSpeed == 1)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_fWalkSpeed;
	}
	else if (nSpeed == 2)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_fRunSpeed;
	}
}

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

FVector AHuman::GetCameraLocation()
{
	return Camera->GetComponentLocation();
}

FRotator AHuman::GetCameraRotation()
{
	return Controller ? Controller->GetControlRotation() : GetBaseAimRotation();
}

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

static bool IsLiveWorld(UWorld* pWorld)
{
	if (!pWorld || !GEngine)
	{
		return false;
	}
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		if (Context.World() == pWorld)
		{
			return true;
		}
	}
	return false;
}

AHuman* AHuman::FindHuman()
{
	if (m_pThis.IsValid() && !IsLiveWorld(m_pThis->GetWorld()))
	{
		m_pThis.Reset();
	}
	if (!m_pThis.IsValid())
	{
		for (TGameObjectIterator<AHuman> It; It; ++It)
		{
			if (IsLiveWorld(It->GetWorld()) && It->GetWorld()->IsGameWorld() && It->IsActorInitialized() && !It->GetName().Contains("_C"))
			{
				m_pThis = *It;
			}
		}
		if (!m_pThis.IsValid())
		{
			for (TGameObjectIterator<AHuman> It; It; ++It)
			{
				if (IsLiveWorld(It->GetWorld()) && It->GetWorld()->IsGameWorld() && It->IsActorInitialized())
				{
					m_pThis = *It;
				}
			}
		}
	}
	return m_pThis.Get();
}

void AHuman::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Cast<APlayerController>(GetController())) return;
	{
		UInventory* pInv = UInventory::GetInventory(this);
		if (m_eHandsState == HS_APPLY)
		{
			m_fApplyTime += DeltaSeconds;
			if (m_fApplyTime > 1.5f)
			{
				m_fApplyTime = 0.0f;
				SetHandsState(HS_EMPTY);
			}
		}
		else
		{
			m_fApplyTime = 0.0f;
			if (m_eHandsState == HS_HOLD && pInv && !pInv->GetCurrentItem())
			{
				SetHandsState(HS_EMPTY);
			}
		}
	}
	{
		APlayerController* pController = Cast<APlayerController>(GetController());
		AActor* pViewTarget = pController->GetViewTarget();
		const bool bCutscene = pViewTarget && pViewTarget != this;
		if (bCutscene != m_bCutsceneHidden)
		{
			m_bCutsceneHidden = bCutscene;
			if (bCutscene)
			{
				m_CutsceneHidden.Reset();
				TArray<AActor*> Hide;
				GetAttachedActors(Hide);
				Hide.Add(this);
				for (AActor* pActor : Hide)
				{
					if (pActor && !pActor->bHidden)
					{
						pActor->SetActorHiddenInGame(true);
						m_CutsceneHidden.Add(pActor);
					}
				}
				if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Hide();
			}
			else
			{
				for (TWeakObjectPtr<AActor>& pActor : m_CutsceneHidden)
				{
					if (pActor.IsValid()) pActor->SetActorHiddenInGame(false);
				}
				m_CutsceneHidden.Reset();
				if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Show();
			}
		}
	}
	if (m_eHandsState == HS_SWEEP)
	{
		m_fThrowTime += DeltaSeconds;
	}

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
					if (pInv->GetFreeSlot() != -1 && (m_eHandsState == HS_EMPTY || m_eHandsState == HS_HOLD))
					{
						m_pMemDragObject = pObject;
						if (pObject->FlatComponent->Mode == EFlatMode::FM_SosedBelt && m_pSosed)
						{
						if (m_pSosed->GetBehavior()) m_pSosed->GetBehavior()->NotifyEffect(ESosedEffect::SF_LeftObject, pObject);
						else m_pSosed->DoRelease(pObject);
						}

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
					PeekDoor(pDoor);
				}
			}
		}
	}

	if (m_nShake == 1)
	{
		m_fShakePhase += DeltaSeconds * 32.0f * PI;
		m_fShakeAmplitude -= DeltaSeconds * 30.0f;
		if (m_fShakeAmplitude < 0.0f)
		{
			m_fShakeAmplitude = 0.0f;
			m_nShake = 0;
		}
		Camera->SetRelativeRotation(FRotator(0.0f, 0.0f, FMath::Sin(m_fShakePhase) * m_fShakeAmplitude));
	}

	if (m_pSosed)
	{
		float fFear = 0.0f;
		float fSoundSpeed = 1.0f;
		ARoom* pSosedRoom = ARoom::FindRoom(m_pSosed->GetActorLocation());
		ARoom* pRoom = ARoom::FindRoom(Camera->GetComponentLocation());
		if (FearParams.m_bFear)
		{
			if (pSosedRoom == pRoom)
			{
				const float fDistance = (m_pSosed->GetActorLocation() - GetActorLocation()).Size();
				fFear = 1.0f;
				if (fDistance > FearParams.MinDistance)
				{
					if (fDistance > FearParams.MaxDistance)
					{
						fFear = 0.15f;
					}
					else
					{
						fFear = 1.0f - (fDistance - FearParams.MinDistance) * 0.75f / (FearParams.MaxDistance - FearParams.MinDistance);
					}
				}
			}

			if (m_pSosed->GetBehavior() && m_pSosed->GetBehavior()->GetMode() == EBehaviorMode::BM_Attack)
			{
				fFear = FMath::Max(fFear, 0.5f);
				fSoundSpeed = 4.0f;
			}
		}

		const float fStep = DeltaSeconds * 2.0f;
		if (FMath::Abs(fFear - FearParams.m_fFear) > fStep)
		{
			FearParams.m_fFear += copysignf(1.0f, fFear - FearParams.m_fFear) * fStep;
		}
		else
		{
			FearParams.m_fFear = fFear;
		}
		PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Fear")), FearParams.m_fFear);

		if (FearParams.m_fFear > 0.0f)
		{
			if (FearParams.m_fShakeTime >= 0.0f)
			{
				FVector vShake = FearParams.m_rShake.Euler();
				FVector vTarget = FearParams.m_rShakeTarget.Euler();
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
				FearParams.m_rShake = FRotator::MakeFromEuler(vShake);
				Camera->SetRelativeRotation(FearParams.m_rShake);
				FearParams.m_fShakeTime -= DeltaSeconds;
				if (FearParams.m_fShakeTime <= 0.0f)
				{
					FearParams.m_fShakeTime = 0.03f;
					const float fAmplitude = FMath::Pow(FearParams.m_fFear, 3.0f) * 0.35f;
					FearParams.m_rShakeTarget = FRotator(FMath::FRand() * 2.0f - 1.0f, FMath::FRand() * 2.0f - 1.0f, 0.0f).GetNormalized() * fAmplitude;
				}
			}
			else
			{
				FearParams.m_fShakeTime = 0.0f;
				FearParams.m_rShake = FRotator::ZeroRotator;
				Camera->SetRelativeRotation(FRotator::ZeroRotator);
			}
		}
		else if (FearParams.m_fShakeTime >= 0.0f)
		{
			FearParams.m_fShakeTime = -1.0f;
		}

		const float fSoundStep = DeltaSeconds * 0.5f * fSoundSpeed;
		if (FMath::Abs(fFear - FearParams.m_fSound) > fSoundStep)
		{
			FearParams.m_fSound += copysignf(1.0f, fFear - FearParams.m_fSound) * fSoundStep;
		}
		else
		{
			FearParams.m_fSound = fFear;
		}
		float fVolume = FMath::Clamp(FearParams.m_fSound / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent1->VolumeMultiplier)
		{
			AudioComponent1->SetVolumeMultiplier(fVolume);
		}
		fVolume = FMath::Clamp((FearParams.m_fSound - 0.33f) / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent2->VolumeMultiplier)
		{
			AudioComponent2->SetVolumeMultiplier(fVolume);
		}
		fVolume = FMath::Clamp((FearParams.m_fSound - 0.66f) / 0.33f, 0.0f, 1.0f);
		if (fVolume != AudioComponent3->VolumeMultiplier)
		{
			AudioComponent3->SetVolumeMultiplier(fVolume);
		}
	}

	FVector vEuler = Controller->GetControlRotation().Euler();
	for (int32 i = 0; i < 3; i++)
	{
		if (m_bFixAxis[i])
		{
			const float fDelta = UFlatStatics::DiffAngle(m_vFixRotation[i], vEuler[i]);
			if (FMath::Abs(fDelta) > m_vFixAngle[i])
			{
				vEuler[i] = m_vFixRotation[i] + copysign(1.0, (double)fDelta) * m_vFixAngle[i];
			}
		}
	}
	Controller->SetControlRotation(FRotator::MakeFromEuler(vEuler));

	if (m_nHideState == 0)
	{
		const bool bCrouching = GetMovementComponent()->IsCrouching();
		if (m_bRun && !m_bRunning && !bCrouching)
		{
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
			m_fRunPhase += GetVelocity().Size() * DeltaSeconds * (PI / 180.0f);
			BaseEyeHeight = FMath::Sin(m_fRunPhase) * 10.0f + m_fRunEyeHeight;
			FRotator Rotation = Controller->GetControlRotation();
			Rotation.Roll = FMath::Sin(m_fRunPhase * 0.5f);
			Controller->SetControlRotation(Rotation);
		}
	}
	else if (m_nHideState == 9)
	{
		if (m_nWindowState == 0)
		{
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
			const FRotator rTarget = m_rWindowRotation + FRotator(15.0f, 0.0f, 0.0f);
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
		if (m_nPeekState != 5 && m_pPeekDoor->GetDoorState() == EDoorState::DS_OPEN)
		{
			Unpeek(true);
		}
		if (m_nPeekState == 0)
		{
			bool bReady = true;
			FVector vLocation = m_pPeekDoor->GetKeyHole()->GetComponentLocation();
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
			if (bReady)
			{
				if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Hide();
				m_nPeekState = 1;
			}
		}
		else if (m_nPeekState == 1)
		{
			FVector vLocation = m_pPeekDoor->GetKeyHole()->GetComponentLocation();
			vLocation += m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? -1.0f : 1.0f) * 40.0f;
			const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			const float fStep = DeltaSeconds * 200.0f;
			if ((vLocal - vCamera).Size() > fStep)
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), (m_vPeekCamera - vCamera).Size() / (m_vPeekCamera - vLocal).Size());
				Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
			}
			else
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 1.0f);
				Camera->SetRelativeLocation(vLocal);
				const FVector vWorld = Camera->GetComponentLocation();
				SetActorLocation(m_pPeekDoor->GetActorLocation() + m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? 1.0f : -1.0f) * 100.0f);
				Camera->SetRelativeLocation(SpringArm->GetComponentTransform().Inverse().TransformPosition(vWorld));
				m_vPeekCamera = Camera->GetRelativeTransform().GetLocation();
				m_nPeekState = 2;
			}
		}
		else if (m_nPeekState == 2)
		{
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
			FVector vLocation = m_pPeekDoor->GetActorLocation();
			vLocation += m_pPeekDoor->GetFrontVector() * (m_bPeekFront ? 1.0f : -1.0f) * 50.0f;
			const FVector vLocal = SpringArm->GetComponentTransform().Inverse().TransformPosition(vLocation);
			const FVector vCamera = Camera->GetRelativeTransform().GetLocation();
			const float fStep = DeltaSeconds * 200.0f;
			if ((vLocal - vCamera).Size() > fStep)
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 1.0f - (m_vPeekCamera - vCamera).Size() / (m_vPeekCamera - vLocal).Size());
				Camera->SetRelativeLocation(vCamera + (vLocal - vCamera).GetSafeNormal() * fStep);
			}
			else
			{
				PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
				Camera->SetRelativeLocation(vLocal);
				m_vPeekCameraWorld = Camera->GetComponentLocation();
				m_nPeekState = 4;
				if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Show();
			}
		}
		else if (m_nPeekState == 4 || m_nPeekState == 5)
		{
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
		if (m_nLadderState == 0)
		{
			if (m_fLadderInput == 0.0f)
			{
				m_bLadderTop = false;
			}
			else
			{
				const float fClimb = m_bLadderTop ? -1.0f : m_fLadderInput;
				SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, fClimb * 100.0f) * DeltaSeconds);
				if (fClimb >= 0.0f)
				{
					if (GetCapsuleComponent()->Bounds.GetBox().Min.Z > m_pLadder->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 100.0f)
					{
						m_nLadderState = 2;
						m_vLadderLocation = GetActorLocation();
					}
				}
				else
				{
					FCollisionQueryParams Params;
					Params.AddIgnoredActor(this);
					FHitResult Hit;
					const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
					if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_PhysicsBody, Params))
					{
						Unhide();
						if (m_bLadderTop)
						{
							m_bFrontBlocked = true;
						}
					}
				}
				m_fLadderInput = 0.0f;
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
			if (m_fLadderInput != 0.0f)
			{
				const float fStep = DeltaSeconds * 100.0f;
				if (m_fLadderInput <= 0.0f)
				{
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
		m_fHideStateTime -= DeltaSeconds;
		if (m_fHideStateTime <= 0.0f)
		{
			m_nHideState = 0;
		}
	}
	else if (m_nHideState == 1)
	{
		if (m_JumpTimes.Num() != 0)
		{
			if (m_JumpTimes[0] - GetWorld()->TimeSeconds >= 4.0f)
			{
				m_JumpTimes.RemoveAt(0);
			}
		}
	}
	else if (m_nHideState == 2)
	{
		if (m_nCupboardState == 0)
		{
			if (m_pCupboard->GetDoorState() == EDoorState::DS_OPEN)
			{
				const float fStep = DeltaSeconds * 500.0f;
				if ((GetActorLocation() - m_vCupboardLocation).Size() <= fStep)
				{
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
			const float fStep = DeltaSeconds * 720.0f;
			FRotator rView = Controller->GetControlRotation();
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
				m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
				Controller->SetControlRotation(FRotator(0.0f, m_pCupboard->GetActorRotation().Yaw + 90.0f, 0.0f));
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
			if (m_vCupboardMove != FVector::ZeroVector)
			{
				const FVector vForward = m_pCupboard->GetActorRotation().Vector();
				const FVector vMove = m_vCupboardMove.GetSafeNormal();
				const FVector vLocation = GetActorLocation();
				SetActorLocation(GetActorLocation() + vForward * (vForward | vMove) * DeltaSeconds * 5.0f);
				if ((GetActorLocation() - m_vCupboardLocation).Size() >= 5.0f)
				{
					SetActorLocation(vLocation);
				}
				m_vCupboardMove = FVector::ZeroVector;
			}
		}
		else if (m_nCupboardState == 3 && m_pCupboard->GetDoorState() == EDoorState::DS_OPEN)
		{
			const float fStep = DeltaSeconds * 500.0f;
			if ((GetActorLocation() - m_vCupboardLocation).Size() > fStep)
			{
				SetActorLocation(GetActorLocation() + (m_vCupboardLocation - GetActorLocation()).GetSafeNormal() * fStep);
			}
			else
			{
				m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
				SetActorLocation(m_vCupboardLocation);
				Unhide();
			}
		}
	}
	else if (m_nHideState == 3)
	{
		if (m_fHidePitch != 0.0f)
		{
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
				{ const FRotator NewRot = GetPlayerController()->GetControlRotation() + FRotator(fStep, 0.0f, 0.0f); GetPlayerController()->SetControlRotation(NewRot); if (!GetPlayerController()->IsLocalController()) GetPlayerController()->ClientSetRotation(NewRot); }
			}
			else
			{
				{ const FRotator NewRot = GetPlayerController()->GetControlRotation() + FRotator(m_fHidePitch, 0.0f, 0.0f); GetPlayerController()->SetControlRotation(NewRot); if (!GetPlayerController()->IsLocalController()) GetPlayerController()->ClientSetRotation(NewRot); }
				m_fHidePitch = 0.0f;
			}
		}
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
		if (m_nCaughtState == 0)
		{
			m_fCaughtAlpha += DeltaSeconds * 500.0f / FMath::Max(1.0f, FMath::Max(FMath::Abs(m_fCaughtYawFrom - m_fCaughtYawTo), FMath::Abs(m_fCaughtPitchFrom - m_fCaughtPitchTo)));
			if (m_fCaughtAlpha >= 1.0f)
			{
				m_fCaughtAlpha = 1.0f;
				m_nCaughtState = 1;
			}
			FRotator rView = Controller->GetControlRotation();
			rView.Yaw = (m_fCaughtYawTo - m_fCaughtYawFrom) * m_fCaughtAlpha + m_fCaughtYawFrom;
			rView.Pitch = FMath::Lerp(m_fCaughtPitchFrom, m_fCaughtPitchTo, m_fCaughtAlpha);
			Controller->SetControlRotation(rView);
		}
		else if (m_nCaughtState == 1)
		{
			m_fCaughtTime += DeltaSeconds;
			if (m_fCaughtTime > 0.65f)
			{
				m_nCaughtState = 2;
			}
		}
	}
	else if (m_nHideState == 5)
	{
		m_pSlip->Elapsed += DeltaSeconds;
		if (m_pSlip->Time > m_pSlip->Elapsed)
		{
			AddMovementInput(m_pSlip->Direction);
		}
		else
		{
			delete m_pSlip;
			m_pSlip = nullptr;
			m_nHideState = 0;
		}
	}
Done:

	if (!m_bEffectStarted)
	{
		m_bEffectStarted = true;
	}

	if (GetVelocity().Size() > 0.0f)
	{
		m_fStepDistance += (GetActorLocation() - m_vStepLocation).Size2D();
		m_vStepLocation = GetActorLocation();
		if (m_fStepDistance > 200.0f)
		{
			m_fStepDistance = 0.0f;
			const FSound* pSound = m_bRunning ? &RunStepSound : (GetMovementComponent()->IsCrouching() ? &CrouchStepSound : &WalkStepSound);
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.1f);
			if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_WorldStatic, Params) && Hit.GetActor() &&
				!Hit.GetActor()->GetClass()->IsChildOf<ALandscape>())
			{
				UGameplayStatics::PlaySound2D(GetWorld(), pSound->Sound);
				UFlatStatics::PlaySound(GetWorld(), *pSound, NULL, false, FVector::ZeroVector, true, GetActorLocation());
			}
		}
	}

	if (Cast<APlayerController>(GetController())->IsInputKeyDown(EKeys::Seven))
	{
		bSaveKeyDown = true;
	}
	else if (bSaveKeyDown)
	{
		bSaveKeyDown = false;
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
		bLoadKeyDown = false;
	}

	bool bCursor = false;
	FHitResult Hit;
	if (CastObject(Hit, true))
	{
		AActor* pActor = Hit.GetActor();
		if (pActor && pActor->IsA<AFlatActor>())
		{
			UActionComponent* pAction = Cast<AFlatActor>(pActor)->GetActionComponent();
			if (pAction && pAction->OnAction.IsBound())
			{
				bCursor = true;
			}
			else
			{
				AFlatActor* pObject = Cast<AFlatActor>(pActor);
				bCursor = pObject->FlatComponent->Type == EFlatType::FT_Physic &&
					pObject->FlatComponent->Mode != EFlatMode::FM_Hold && pObject->IsTakeable();
			}
		}
	}
	UCursor* pCursor = UCursor::GetInstance();
	if (pCursor && !m_bCutsceneHidden) pCursor->SetCursor(bCursor);
}

void AHuman::Hide(AFlatActor* pPlace)
{
	m_nHideState = 3;
	m_pHidePlace = pPlace;
	m_vHideStart = GetActorLocation();
	m_fHideAlpha = 0.0f;
	if (!pPlace->GetHideHumanComponent()->bDownFirst)
	{
		m_vHideFront = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation() + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
		m_vHideFront.Z = m_vHideStart.Z;
	}
	else
	{
		m_vHideFront = m_vHideStart + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
		m_vHideFront.Z = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation().Z + m_pHidePlace->GetHideHumanComponent()->EyesDelta.Z;
	}
	m_vHideUnder = m_pHidePlace->GetHideHumanComponent()->CalcBodyLocation() + m_pHidePlace->GetHideHumanComponent()->EyesDelta;
	if (m_pHidePlace->GetHideHumanComponent()->TargetPitch == 0.0f)
	{
		m_fHidePitch = 0.0f;
	}
	else
	{
		m_fHidePitch = UFlatStatics::DiffAngle(Cast<APlayerController>(Controller)->GetControlRotation().Pitch, m_pHidePlace->GetHideHumanComponent()->TargetPitch);
	}
	m_fHideTime = 0.0f;
	m_nHideStep = 0;
	GetCharacterMovement()->Deactivate();
	if (m_pSosed)
	{
		m_pSosed->NotifyHide(pPlace);
	}
}

void AHuman::CupboardHide(ACupboard* pCupboard)
{
	m_nHideState = 2;
	m_pCupboard = pCupboard;
	m_nCupboardState = 0;

	m_pCupboard->SetDoorState(EDoorState::DS_OPENING);

	m_vCupboardLocation = m_pCupboard->GetActorLocation() + (m_pCupboard->GetActorRotation() - FRotator(0.0f, 90.0f, 0.0f)).Vector() * 3.0f;
	m_vCupboardLocation.Z = GetActorLocation().Z;
	GetCharacterMovement()->Deactivate();
	if (m_pSosed)
	{
		m_pSosed->NotifyHide(pCupboard);
	}
}

void AHuman::Die(const FVector& Location)
{
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 2 || m_nHideState == 3 || m_nHideState == 8 || m_nHideState == 9)
	{
		if (m_nHideState == 8)
		{
			Camera->SetRelativeLocation(m_vPeekCameraLocation);
			PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
		}
		m_nHideState = 4;
		const FRotator From = Controller->GetControlRotation();
		const FRotator To = (Location - Camera->GetComponentLocation()).Rotation();
		m_fCaughtYawFrom = From.Yaw;
		m_fCaughtYawTo = From.Yaw + FMath::FindDeltaAngleDegrees(From.Yaw, To.Yaw);
		m_fCaughtPitchFrom = FRotator::NormalizeAxis(From.Pitch);
		m_fCaughtPitchTo = m_fCaughtPitchFrom + FMath::FindDeltaAngleDegrees(m_fCaughtPitchFrom, To.Pitch);
		m_fCaughtAlpha = 0.0f;
		m_fCaughtTime = 0.0f;
		m_nCaughtState = 0;
		UGameplayStatics::PlaySound2D(GetWorld(), DieSound);
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->Deactivate();
	}
}

void AHuman::MakeTrapped(ATrap* pTrap)
{
	m_pTrap = pTrap;
	m_nHideState = 1;
	m_nShake = 1;
	m_fShakePhase = 0.0f;
	m_fShakeAmplitude = 8.0f;
	m_rTrapRotation = Controller->GetControlRotation();
	InTrap();
}

void AHuman::PeekDoor(ADoor* pDoor)
{
	m_pPeekDoor = pDoor;
	m_nPeekState = 0;
	m_vPeekCameraLocation = Camera->GetRelativeTransform().GetLocation();
	m_rPeekRotation = Controller->GetControlRotation();
	m_bPeekFront = m_pPeekDoor->CheckFront(GetActorLocation());
	GetCharacterMovement()->Deactivate();
	m_nHideState = 8;
}

APlayerController* AHuman::GetPlayerController()
{
	return Cast<APlayerController>(Controller);
}

bool AHuman::CastObject(FHitResult& OutHit, bool bHeld)
{
	APlayerController* PlayerController = Cast<APlayerController>(Controller);
	if (!PlayerController || !PlayerController->PlayerCameraManager) return false;
	const FVector vDirection = PlayerController->PlayerCameraManager->GetCameraRotation().Vector();
	const FVector vStart = PlayerController->PlayerCameraManager->GetCameraLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (m_pSosed)
	{
		Params.AddIgnoredActor(m_pSosed);
	}
	UInventory* pInventory = UInventory::GetInventory(this);
	AFlatActor* pItem = pInventory ? pInventory->GetCurrentItem() : nullptr;
	if (pItem)
	{
		Params.AddIgnoredActor(pItem);
	}
	const FVector vEnd = vStart + vDirection * (ActiveDistance);
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByChannel(Hits, vStart, vEnd, ECC_PhysicsBody, Params);
	for (int32 i = 0; i < Hits.Num(); i++)
	{
		if (!Hits[i].GetActor() || (Hits[i].GetActor() &&
			!((Hits[i].GetActor()->GetClass()->IsChildOf<AWater>() && Cast<AWater>(Hits[i].GetActor())->Mode != EWaterMode::WM_Ice) ||
			Hits[i].GetActor()->GetClass()->IsChildOf<APhysicsVolume>())))
		{
			if (Hits[i].GetActor() && Hits[i].GetActor()->GetClass()->IsChildOf<AFlatActor>())
			{
				if (!bHeld && Cast<AFlatActor>(Hits[i].GetActor())->FlatComponent->Mode == EFlatMode::FM_Hold)
				{
					return false;
				}
				OutHit = Hits[i];
				return true;
			}
			return false;
		}
	}
	return false;
}

void AHuman::WindowClimb(AWindow* pWindow)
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
	if (nIndex >= 0)
	{
		m_vWindowDirection = (pWindow->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector();
		if (((GetActorLocation() - pWindow->GetCenter()).GetSafeNormal() | m_vWindowDirection) < 0.0f)
		{
			m_vWindowDirection = -m_vWindowDirection;
		}
		m_vWindowCenter = pWindow->GetGlass(nIndex)->Bounds.GetBox().GetCenter() + m_vWindowDirection * 10.0f;
		m_nHideState = 9;
		m_nWindowState = 0;
		m_pWindow = pWindow;
		m_fWindowRadius = GetCapsuleComponent()->GetScaledCapsuleRadius();
		const FVector vStart = m_vWindowCenter - m_vWindowDirection * 100.0f;
		FHitResult FloorHit;
		const bool bFloor = GetWorld()->LineTraceSingleByChannel(FloorHit, vStart, vStart - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody);
		const FVector vFloor = bFloor ? FloorHit.ImpactPoint : vStart;
		m_fWindowFloor = vFloor.Z;
		m_vWindowStart = GetActorLocation();
		m_rWindowRotation = Controller->GetControlRotation();
		m_fWindowAlpha = 0.0f;
		m_fWindowDistance = (GetActorLocation() - m_vWindowStart).Size();
		GetCharacterMovement()->Deactivate();
	}
}

void AHuman::InputMoveFront(float Value)
{
	if (m_nHideState == 0)
	{
		if (!m_bFrontBlocked || Value < 0.0f)
		{
			AddMovementInput(GetControlRotation().Vector(), Value, true);
			if (Value > 0.0f)
			{
				const FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius() + 5.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(this);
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
								if (!pLadder->CheckEnterFront(GetActorLocation()))
								{
									if (pLadder->CheckEnterBack(GetActorLocation()))
									{
										FVector vView = Controller->GetControlRotation().Vector();
										vView.Z = 0.0f;
										vView.Normalize();
										if ((vView | pLadder->GetFrontVector()) > 0.7f)
										{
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
									FVector vView = Controller->GetControlRotation().Vector();
									vView.Z = 0.0f;
									vView.Normalize();
									if (FMath::Acos(-pLadder->GetFrontVector() | vView) < 20.0f * PI / 180.0f)
									{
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
			m_vCupboardMove += GetControlRotation().Vector() * Value;
		}
	}
	else if (m_nHideState == 7 && Value != 0.0f)
	{
		m_fLadderInput = Value;
	}
}

void AHuman::InputMoveRight(float Value)
{
	if (m_nHideState == 0)
	{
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
		m_pSlip->pCause->Destroy();
		delete m_pSlip;
		m_pSlip = nullptr;
		m_nHideState = 0;
		EventSlippingOnBanana();
	}
}

void AHuman::InputFrontOff()
{
	m_bFrontBlocked = false;
}

void AHuman::InputActionOn()
{
	m_fActionTime = 0.0f;
	bool bTaken = false;
	OnActionPressed.Broadcast(bTaken);
}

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
		m_pCupboard->SetDoorState(EDoorState::DS_OPENING);
		m_nCupboardState = 3;
		m_vCupboardLocation = m_pCupboard->GetActorLocation() + (m_pCupboard->GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector() * 150.0f;
		m_vCupboardLocation.Z = GetActorLocation().Z;
	}
	else if (m_nHideState == 3)
	{
		if (m_nHideStep == 2)
		{
			m_nHideStep = 3;
			m_fHideAlpha = 0.0f;
			m_fHidePitch = UFlatStatics::DiffAngle(GetPlayerController()->GetControlRotation().Pitch, 0.0f);
		}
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
			if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Show();
		}
	}
}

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

void AHuman::InputTurnY(float Value)
{
	if (m_nHideState == 0 || m_nHideState == 1 || m_nHideState == 2 || m_nHideState == 3 || m_nHideState == 7 ||
		(m_nHideState == 8 && m_nPeekState == 2))
	{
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
	if (pInv->GetCurrentItem())
	{
		AFlatActor* pItem = pInv->GetCurrentItem();
		bool bApplied = false;
		if (pItem->GetApplyComponent())
		{
			FHitResult Hit;
			CastObject(Hit, true);
			AFlatActor* pTarget = Cast<AFlatActor>(Hit.GetActor());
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

void AHuman::InputDropOn()
{
	if (m_eHandsState == HS_HOLD)
	{
		m_fThrowTime = 0.0f;
		SetHandsState(HS_SWEEP);
	}
}

void AHuman::InputDropOff()
{
	if (m_eHandsState == HS_SWEEP)
	{
		SetHandsState(HS_START_THROW);
	}
}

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

void AHuman::Reborn()
{
	SetSpeed(1);
	if (m_pTrap)
	{
		m_pTrap->SetGrabObject(nullptr);
		m_pTrap = nullptr;
		Jump();
	}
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

void AHuman::Unhide()
{
	m_nHideState = 0;
	m_bRun = false;
	BaseEyeHeight = m_fBaseEyeHeight;
	GetCharacterMovement()->Activate(false);
	PostProcessFearDynamic->SetScalarParameterValue(FName(TEXT("Hole")), 0.0f);
	if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Show();
	UnCrouch(false);
	FearParams.m_bFear = true;
	for (int32 i = 0; i < 3; i++)
	{
		m_bFixAxis[i] = false;
	}
}

void AHuman::SetFixRotation(bool bFix, int32 Axis, float Angle)
{
	m_bFixAxis[Axis] = bFix;
	if (bFix)
	{
		m_vFixRotation[Axis] = Controller->GetControlRotation().Euler()[Axis];
		m_vFixAngle[Axis] = Angle;
	}
}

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
	UInventory* pInv = UInventory::GetInventory(this);
	check(pInv);
	switch (m_eHandsState)
	{
	case HS_EMPTY:
		if (m_nMemSlot != -1 && (OldState == HS_THROW || OldState == HS_WAIT_CHANGE))
		{
			SelectSlot(m_nMemSlot);
		}
		break;
	case HS_CATCH:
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
	case HS_APPLY:
		pInv->Retrieve(&m_nMemSlot);
		break;
	}
}

TEnumAsByte<EHandsState> AHuman::GetHandsState() const
{
	return m_eHandsState;
}

AFlatActor* AHuman::GetDragObject() const
{
	if (m_eHandsState == HS_START_DRAG)
	{
		return m_pMemDragObject;
	}
	if (m_eHandsState == HS_WAIT_CHANGE)
	{
		UInventory* pInv = UInventory::GetInventory((AHuman*)this);
		check(pInv);
		return pInv->GetCurrentItem();
	}
	return NULL;
}

void AHuman::StoreObject(AFlatActor* pObject)
{
	if (!pObject)
	{
		return;
	}
	pObject->SetActorRotation(FRotator(0.0f, pObject->GetActorRotation().Yaw, 0.0f));
	Cast<UPrimitiveComponent>(pObject->GetRootComponent())->UpdateBounds();
	Cast<UPrimitiveComponent>(pObject->GetRootComponent())->SetPhysicsLinearVelocity(FVector::ZeroVector);
	const FVector vStart = Camera->GetComponentLocation();
	FRotator rView = Controller->GetControlRotation();
	if (rView.Pitch > 180.0f && rView.Pitch < 300.0f)
	{
		rView.Pitch = 300.0f;
	}
	FHitResult Hit;
	FVector vOrigin;
	FVector vExtent;
	pObject->GetActorBounds(true, vOrigin, vExtent);
	vOrigin -= pObject->GetTargetLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(pObject);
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
			vLocation = Hit.Location - rView.Vector() - pObject->GetPrimitiveComponent()->Bounds.GetBox().GetExtent().Size2D();
		}
		else
		{
			vLocation = vStart + rView.Vector() * PassiveDistance;
		}
	}
	pObject->SetActorLocation(vLocation);
	UE_LOG(LogTemp, Warning, TEXT("ThrowInventoryItem p=%p pos=%s"), pObject, *pObject->GetActorLocation().ToString());
	pObject->FlatComponent->m_ePendingMode = EFlatMode::FM_Free;
	pObject->FlatComponent->m_fPendingModeTime = 0.05f;
}

AFlatActor* AHuman::GetCurrentItem()
{
	UInventory* pInv = UInventory::GetInventory(this);

	return IsValid(pInv) ? pInv->GetCurrentItem() : nullptr;
}

bool AHuman::IsCylinderInside(const FVector& vLocation)
{
	return (GetActorLocation() - vLocation).Size2D() <= GetCapsuleComponent()->GetScaledCapsuleRadius() &&
		FMath::Abs(GetActorLocation().Z - vLocation.Z) <= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

bool AHuman::IsCylinderInside(AActor* pActor)
{
	return IsCylinderInside(pActor->GetActorLocation());
}
void AHuman::OnBucketFall()
{
	m_fBucketEffect[0] = 1.0f;
	m_fBucketEffect[1] = 1.0f;
	m_fBucketEffect[2] = 1.0f;
	m_bBucketEffectOn = false;
	m_nBucketEffect = 2;
	m_fBucketEffectTime = 3.0f;
	m_fBucketEffect[3] = 0.25f;
}

