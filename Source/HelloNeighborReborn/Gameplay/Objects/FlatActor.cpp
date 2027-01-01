// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HideHumanComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"

ALocationPoint::ALocationPoint()
{
	PrimaryActorTick.bCanEverTick = false;
	m_pParentActor = nullptr;
	m_pSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
	RootComponent = m_pSceneComponent;
}

void ALocationPoint::SetParentObject(AFlatActor* pActor)
{
	m_pParentActor = pActor;
}

bool ALocationPoint::IsScannerVisible(FScanResult& Result, ASosed* pSosed)
{
	const FVector vPos = GetActorLocation();
	const FVector vParentPos = m_pParentActor->GetActorLocation();
	SetActorLocation(vParentPos);
	if (!m_pParentActor->IsIgnoreScanner() && m_pParentActor->GetTimeIgnoreNeighborn() < 0.0f && FVector::Dist(vPos, vParentPos) > 50.0f && m_pParentActor->IsOverlapHeighborHome(pSosed))
	{
		Result.m_vPos = vPos;
		Result.m_fValue = m_pParentActor->GetSuspicion();
		return true;
	}
	return false;
}

AFlatActor::AFlatActor()
{
	m_bPickUp = true;
	m_pSosed = nullptr;
	m_fSuspicion = 1.0f;
	m_pLocationPoint = nullptr;
	m_bIgnoreScanner = false;
	m_bIgnoreLoopSound = false;
	m_bPostBeginPlay = false;
	m_bLoad = false;
	m_nChangeState = 0;
	m_nCountChanges = 0;
	PrimaryActorTick.bCanEverTick = true;
	m_nIdleSelect = 0;
	m_fTimeIgnoreNeighborn = 0.0f;
	m_nFrameVisibleScanner = 0;
	m_pMagnetActor = nullptr;
	FlatComponent = CreateDefaultSubobject<UFlatComponent>(TEXT("FlatComponent"));
	WaterComponent = CreateDefaultSubobject<UWaterComponent>(TEXT("WaterComponent"));
	AttacherComponent = CreateDefaultSubobject<UAttacherComponent>(TEXT("AttacherComponent"));
	OnActorHit.AddDynamic(this, &AFlatActor::OnHit);
}

void AFlatActor::BeginPlay()
{
	Super::BeginPlay();
	m_StartTransform = GetTransform();
	for (int32 i = 0; i < GetComponents().Num(); ++i)
	{
		UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(GetComponents()[FSetElementId::FromInteger(i)]);
		if (pPrimitive)
		{
			pPrimitive->bGenerateOverlapEvents = true;
			if (pPrimitive->GetBodyInstance())
			{
				pPrimitive->GetBodyInstance()->SetInstanceNotifyRBCollision(true);
				pPrimitive->GetBodyInstance()->SetMassScale(10.0f);
			}
			if (!FlatComponent->bIgnoreChannelFlat)
			{
				pPrimitive->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
			}
			if (FlatComponent->bIgnorePawns)
			{
				pPrimitive->SetCollisionObjectType(ECC_GameTraceChannel5);
				pPrimitive->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
				pPrimitive->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
				pPrimitive->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
			}
		}
	}
	exData.DropLocation = GetActorLocation();
	lookCheck = RandFloat(0.33f);
	m_pSosed = ASosed::FindSosed();
	looking = false;
	noColideSoundTime = 10.0f;
	if (!m_pLocationPoint)
	{
		m_pLocationPoint = GetWorld()->SpawnActor<ALocationPoint>();
		m_pLocationPoint->SetParentObject(this);
		ResetPositionLocationPoint();
	}
}

void AFlatActor::Destroyed()
{
	FlatComponent->WakeupNeighbors();
	OnDestroy.Broadcast();
	ASosed* pSosed = ASosed::FindSosed();
	if (pSosed)
	{
		pSosed->DestroyActor(this);
	}
	Super::Destroyed();
	if (m_pLocationPoint)
	{
		m_pLocationPoint->SetParentObject(nullptr);
		m_pLocationPoint->ConditionalBeginDestroy();
		m_pLocationPoint = nullptr;
	}
}

void AFlatActor::Tick(float DeltaTime)
{
	if (!m_bPostBeginPlay)
	{
		m_bPostBeginPlay = true;
		PostBeginPlay();
	}
	Super::Tick(DeltaTime);
	++m_nFrameVisibleScanner;
	noColideSoundTime += DeltaTime;
	m_fSuspicion = FMath::Max(m_fSuspicion - DeltaTime * 0.01f, 0.1f);
	exData.m_fWaitCheckFly -= DeltaTime;
	m_fTimeIgnoreNeighborn -= DeltaTime;
	if (IsFlying())
	{
		if (exData.m_pThrowCharacter && !m_bIgnoreScanner && m_fTimeIgnoreNeighborn < 0.0f && m_nFrameVisibleScanner > 5 && m_pSosed && m_pSosed->ScannerComponent->IsVisibleActor(this))
		{
			if (m_pSosed->IsIgnoreMovingObject())
			{
				m_fTimeIgnoreNeighborn = 1.0f;
			}
			else if (m_pSosed->GetBehavior())
			{
				m_pSosed->GetBehavior()->NotifyLook(this);
			}
		}
		if (exData.m_bPowerThrow && exData.m_fWaitCheckFly < 0.0f)
		{
			exData.m_bPowerThrow = false;
		}
	}
	else if (exData.m_pThrowCharacter && exData.m_fWaitCheckFly < 0.0f)
	{
		exData.m_pThrowCharacter = nullptr;
	}
}

bool AFlatActor::IsScannerVisible(FScanResult& Result, ASosed* pSosed)
{
	bool bResult = false;
	const FVector vPos = GetActorLocation();
	const FVector vPointPos = m_pLocationPoint->GetActorLocation();
	ResetPositionLocationPoint();
	if (!m_bIgnoreScanner)
	{
		if (FVector::Dist(vPointPos, vPos) > 75.0f && m_nFrameVisibleScanner > 5 && m_fTimeIgnoreNeighborn < 0.0f && IsOverlapHeighborHome(pSosed))
		{
			Result.m_fValue = m_fSuspicion;
			Result.m_pObject = this;
			bResult = true;
		}
		else if (m_nChangeState != 0)
		{
			if (IsOverlapHeighborHome(pSosed))
			{
				if (IsA(ADoor::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamOpenCloseDoor, m_fSuspicion);
					Result.m_eType = FScanResult::DOOR;
				}
				else if (IsA(ATrap::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamOpenCloseTrap, m_fSuspicion);
					Result.m_eType = FScanResult::TRAP;
				}
				else if (IsA(ATV::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamOnOffTV, m_fSuspicion);
					Result.m_eType = FScanResult::TUMBLER;
				}
				else if (IsA(AStand::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamInOutStand, m_fSuspicion);
				}
				else if (IsA(ASwitcher::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamOnOffLight, m_fSuspicion);
					Result.m_eType = FScanResult::TUMBLER;
				}
				else if (IsA(ABulb::StaticClass()))
				{
					Result.m_fValue = FMath::Max(pSosed->m_fParamOnOffLight, m_fSuspicion);
				}
				else if (IsA(AVideoCamera::StaticClass()))
				{
					Result.m_fValue = m_fSuspicion;
					Result.m_eType = FScanResult::CAMERA;
				}
				else if (IsA(ARadio::StaticClass()))
				{
					Result.m_fValue = m_fSuspicion;
					Result.m_eType = FScanResult::TUMBLER;
				}
				else
				{
					Result.m_fValue = m_fSuspicion;
				}
				Result.m_pObject = this;
				bResult = true;
			}
			m_nChangeState = 0;
		}
		else if (IsA(AFlashlight::StaticClass()) && ((AFlashlight*)this)->GetTumblerState() == ETumblerState::TUMBLER_ON && FlatComponent->Mode == EFlatMode::FM_HumanHand)
		{
			if (IsOverlapHeighborHome(pSosed))
			{
				Result.m_fValue = 1.2f;
				Result.m_eType = FScanResult::FLASHLIGHT;
				Result.m_pObject = this;
				bResult = true;
			}
			m_nChangeState = 0;
		}
	}
	m_nFrameVisibleScanner = 0;
	m_fSuspicion = 1.2f;
	return bResult;
}

void AFlatActor::RefreshGameData()
{
	EventRefreshGameData();
	m_nChangeState = 0;
	ResetPositionLocationPoint();
}

void AFlatActor::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("AFlatActor::Load() pJsonObject == nullptr"));
		return;
	}
	if (RootComponent->Mobility == EComponentMobility::Movable)
	{
		FVector vPos;
		FRotator Rot;
		JSON::GetJsonValue(pJsonObject, TEXT("Position"), vPos);
		SetActorLocation(vPos, false, nullptr, ETeleportType::TeleportPhysics);
		JSON::GetJsonValue(pJsonObject, TEXT("Rotation"), Rot);
		SetActorRotation(Rot);
		ResetPositionLocationPoint();
	}
	OnLoad(pJsonObject);
	m_bLoad = true;
}

void AFlatActor::LoadPost()
{
	OnPostLoad();
}

void AFlatActor::Pre_Save()
{
	OnPreSave();
}

void AFlatActor::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("AFlatActor::Save() pJsonObject == nullptr"));
		return;
	}
	pJsonObject->SetStringField(TEXT("ClassGeneratedBy"), GetClass()->GetPathName());
	JSON::SetJsonValue(pJsonObject, TEXT("Position"), GetActorLocation());
	JSON::SetJsonValue(pJsonObject, TEXT("Rotation"), GetActorRotation());
	OnSave(pJsonObject);
}

bool AFlatActor::IsActionComponent(UPrimitiveComponent* pComponent)
{
	bool bResult = false;
	OnIsActionComponent(pComponent, bResult);
	return bResult;
}

void AFlatActor::OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent)
{
	OnEventAction(pActionMaker, pSpecialComponent);
}

void AFlatActor::ResetPositionLocationPoint()
{
	if (m_pLocationPoint)
	{
		m_pLocationPoint->SetActorLocation(GetActorLocation());
	}
}

UPrimitiveComponent* AFlatActor::GetPrimitiveComponent() const
{
	return Cast<UPrimitiveComponent>(RootComponent);
}

UElectricComponent* AFlatActor::GetElectricComponent()
{
	return Cast<UElectricComponent>(GetComponentByClass(UElectricComponent::StaticClass()));
}

UApplyComponent* AFlatActor::GetApplyComponent()
{
	return Cast<UApplyComponent>(GetComponentByClass(UApplyComponent::StaticClass()));
}

UFlatComponent* AFlatActor::GetFlatComponent()
{
	return FlatComponent;
}

UInteractiveComponent* AFlatActor::GetInteractiveComponent()
{
	return Cast<UInteractiveComponent>(GetComponentByClass(UInteractiveComponent::StaticClass()));
}

UAttacherComponent* AFlatActor::GetAttacherComponent()
{
	return AttacherComponent;
}

UHideHumanComponent* AFlatActor::GetHideHumanComponent()
{
	return Cast<UHideHumanComponent>(GetComponentByClass(UHideHumanComponent::StaticClass()));
}

void AFlatActor::SetPickUp(bool PickUp)
{
	m_bPickUp = PickUp;
}

FVector AFlatActor::GetCenter()
{
	return GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
}

bool AFlatActor::IsFlying() const
{
	return FlatComponent->Mode == EFlatMode::FM_Free && GetVelocity().Size() > 50.0f && FlatComponent->Type == EFlatType::FT_Physic;
}

bool AFlatActor::IsTaked()
{
	return FlatComponent->Mode == EFlatMode::FM_HumanHand || FlatComponent->Mode == EFlatMode::FM_SosedHand || FlatComponent->Mode == EFlatMode::FM_SosedBelt;
}

void AFlatActor::PlaySound(const FSound& sound, bool realPlay, bool sosedNotify, const FVector& notifyLocation)
{
	UFlatStatics::PlaySound(GetWorld(), sound, this, realPlay, GetCenter(), sosedNotify, notifyLocation);
}

void AFlatActor::PlaySound(const FSound& sound, bool realPlay, bool sosedNotify)
{
	PlaySound(sound, realPlay, sosedNotify, GetCenter());
}

AFlatActor* AFlatActor::FindByName(const FString& name)
{
	for (TObjectIterator<AFlatActor> it; it; ++it)
	{
		if (it->IsActorInitialized() && it->GetName() == name)
		{
			return *it;
		}
	}
	return nullptr;
}

void AFlatActor::SetIgnoreScanner(bool Ignore)
{
	m_bIgnoreScanner = Ignore;
	if (!Ignore)
	{
		ResetPositionLocationPoint();
	}
}

void AFlatActor::SetTimeIgnoreNeighborn(float fTime)
{
	m_fTimeIgnoreNeighborn = fTime;
}

void AFlatActor::ClearState()
{
	m_nChangeState = 0;
}

void AFlatActor::Throw(ACharacter* pCharacter)
{
	OnThrow(pCharacter);
}

void AFlatActor::SetIdleSelect(uint32 nSelect)
{
	m_nIdleSelect = nSelect;
}

void AFlatActor::SetIgnoreLoopSound(bool bIgnore)
{
	m_bIgnoreLoopSound = bIgnore;
}

bool AFlatActor::IsOverlapHeighborHome(ASosed* pSosed) const
{
	if (!pSosed->GetHomeBox())
	{
		return false;
	}
	FCollisionShape Shape;
	UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(RootComponent);
	if (pPrimitive)
	{
		Shape.SetSphere(pPrimitive->Bounds.SphereRadius);
	}
	return pSosed->GetHomeBox()->OverlapComponent(GetActorLocation(), GetActorRotation().Quaternion(), Shape);
}

void AFlatActor::ChangeState(EChangeState State)
{
	m_nChangeState ^= 1 << State;
}

void AFlatActor::BeginMagnet(AActor* MagnetActor)
{
	if (!m_pMagnetActor)
	{
		m_pMagnetActor = MagnetActor;
	}
}

void AFlatActor::EndMagnet()
{
	m_pMagnetActor = nullptr;
}

void AFlatActor::AttachToMagnet()
{
}

void AFlatActor::OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit)
{
	if (GetVelocity().Size() > 100.0f && normalImpulse.Size() > 4000.0f && noColideSoundTime > 0.1f)
	{
		noColideSoundTime = 0.0f;
		PlaySound(FlatComponent->CollideSound, true, false, GetCenter());
	}
	if (AWindow* pWindow = Cast<AWindow>(pOtherActor))
	{
		pWindow->OnCollide(this, normalImpulse, hit.GetComponent());
	}
	FlatComponent->OnHitDelegate.Broadcast(pOtherActor, normalImpulse, hit);
}
