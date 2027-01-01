#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/LocationPoint.h"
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
#include "Gameplay/Human/HideHumanComponent.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

AFlatActor::AFlatActor()
	: m_fNoise(1.0f)
	, m_pLocationPoint(nullptr)
	, m_bInSosedHand(false)
	, m_bInspected(false)
	, m_bPostBeginPlay(false)
	, m_nChangeStates(0)
	, m_nHeardCount(0)
	, m_nIdleUsed(0)
	, m_fNoiseDelay(0.0f)
	, m_nNoiseTicks(0)
{
	PrimaryActorTick.bCanEverTick = true;
	FlatComponent = CreateDefaultSubobject<UFlatComponent>(TEXT("FlatComponent"));
	WaterComponent = CreateDefaultSubobject<UWaterComponent>(TEXT("WaterComponent"));
	AttacherComponent = CreateDefaultSubobject<UAttacherComponent>(TEXT("AttacherComponent"));
	HelperComponent = CreateDefaultSubobject<UHelperComponent>(TEXT("HelperComponent"));
	HelperComponent->OnTransformSave.AddUObject(this, &AFlatActor::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AFlatActor::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AFlatActor::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AFlatActor::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AFlatActor::OnReadState);
	OnActorHit.AddDynamic(this, &AFlatActor::OnHit);
}

void AFlatActor::BeginPlay()
{
	Super::BeginPlay();

	m_StartTransform = GetTransform();
	for (int32 i = 0; i < GetComponents().Num(); i++)
	{
		UPrimitiveComponent* pPC = Cast<UPrimitiveComponent>(GetComponents()[FSetElementId::FromInteger(i)]);
		if (pPC)
		{
			pPC->bGenerateOverlapEvents = true;
			if (pPC->GetBodyInstance())
			{
				pPC->GetBodyInstance()->SetInstanceNotifyRBCollision(true);
				pPC->GetBodyInstance()->SetMassScale(10.0f);
			}
			pPC->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
			if (FlatComponent->bIgnorePawns)
			{
				pPC->SetCollisionObjectType(ECC_GameTraceChannel5);
				pPC->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
				pPC->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
				pPC->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
			}
		}
	}
	m_vStartLocation = GetActorLocation();
	for (int32 i = 0; i < 2; i++)
	{
		OnTransformSave(i);
	}
	m_fSightTimer = FMath::FRand() * 0.33f;
	m_pSosed = ASosed::FindSosed();
	m_bSeen = false;
	m_fCollideTime = 10.0f;
	if (!m_pLocationPoint)
	{
		m_pLocationPoint = GetWorld()->SpawnActor<ALocationPoint>();
		m_pLocationPoint->m_pFlatActor = this;
		ResetLocationPoint();
	}
}

void AFlatActor::Tick(float DeltaSeconds)
{
	if (!m_bPostBeginPlay)
	{
		m_bPostBeginPlay = true;
		PostBeginPlay();
		return;
	}
	Super::Tick(DeltaSeconds);

	m_nNoiseTicks++;
	m_fNoise = FMath::Max(m_fNoise - DeltaSeconds * 0.01f, 0.1f);
	m_fCollideTime += DeltaSeconds;
	m_fNoiseDelay -= DeltaSeconds;
	if (IsFlying() && m_fNoiseDelay < 0.0f && m_nNoiseTicks > 5 && m_pSosed && m_pSosed->IsVisibleActor(this))
	{
		if (m_pSosed->m_fFlyingDelay > 0.0f)
		{
			// the Neighbor pushes things around: not this one for a second
			m_fNoiseDelay = 1.0f;
		}
		else if (m_pSosed->GetBehavior())
		{
			m_pSosed->GetBehavior()->NotifyObjectMoved(this);
		}
	}
}

void AFlatActor::Destroyed()
{
	FlatComponent->WakeNeighbours();
	OnFlatDestroyed.Broadcast();
	ASosed* pSosed = ASosed::FindSosed();
	if (pSosed)
	{
		pSosed->RemoveScanTasks(this);
	}
	Super::Destroyed();
	if (m_pLocationPoint)
	{
		m_pLocationPoint->m_pFlatActor = nullptr;
		m_pLocationPoint->ConditionalBeginDestroy();
		m_pLocationPoint = nullptr;
	}
}

bool AFlatActor::ScanNoise(FScanResult& Noise, ASosed* pSosed)
{
	const FVector Location = GetActorLocation();
	const FVector PointLocation = m_pLocationPoint->GetActorLocation();
	ResetLocationPoint();
	bool bResult = false;
	if (!m_bInSosedHand)
	{
		if (FVector::Dist(PointLocation, Location) > 75.0f && m_nNoiseTicks > 5 && m_fNoiseDelay < 0.0f && IsInHome(pSosed))
		{
			Noise.m_fLoudness = m_fNoise;
			Noise.m_pObject = this;
			bResult = true;
		}
		else if (m_nChangeStates != 0)
		{
			if (IsInHome(pSosed))
			{
				if (IsA(ADoor::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamOpenCloseDoor, m_fNoise);
					Noise.m_nType = 1;
				}
				else if (IsA(ATrap::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamOpenCloseTrap, m_fNoise);
					Noise.m_nType = 6;
				}
				else if (IsA(ATV::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamOnOffTV, m_fNoise);
					Noise.m_nType = 7;
				}
				else if (IsA(AStand::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamInOutStand, m_fNoise);
				}
				else if (IsA(ASwitcher::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamOnOffLight, m_fNoise);
					Noise.m_nType = 7;
				}
				else if (IsA(ABulb::StaticClass()))
				{
					Noise.m_fLoudness = FMath::Max(pSosed->m_fParamOnOffLight, m_fNoise);
				}
				else if (IsA(AVideoCamera::StaticClass()))
				{
					Noise.m_fLoudness = m_fNoise;
					Noise.m_nType = 5;
				}
				else
				{
					if (IsA(ARadio::StaticClass()))
					{
						Noise.m_nType = 7;
					}
					Noise.m_fLoudness = m_fNoise;
				}
				Noise.m_pObject = this;
				bResult = true;
			}
			m_nChangeStates = 0;
		}
		else if (IsA(AFlashlight::StaticClass()) && ((AFlashlight*)this)->GetTumblerState() == ETumblerState::TUMBLER_ON && FlatComponent->Mode == EFlatMode::FM_HumanHand)
		{
			// the flashlight on in the player's hands
			if (IsInHome(pSosed))
			{
				Noise.m_fLoudness = 1.2f;
				Noise.m_nType = 9;
				Noise.m_pObject = this;
				bResult = true;
			}
			m_nChangeStates = 0;
		}
	}
	m_nNoiseTicks = 0;
	m_fNoise = 1.2f;
	return bResult;
}

bool AFlatActor::IsActionComponent(UPrimitiveComponent* pComponent)
{
	return true;
}

// The object as a sphere (of its bounds) in the Neighbor's Home box
bool AFlatActor::IsInHome(ASosed* pSosed)
{
	if (!pSosed->GetHome())
	{
		return false;
	}
	FCollisionShape Shape;
	UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(RootComponent);
	if (pPrimitive)
	{
		Shape.SetSphere(pPrimitive->Bounds.SphereRadius);
	}
	return pSosed->GetHome()->OverlapComponent(GetActorLocation(), GetActorRotation().Quaternion(), Shape);
}

void AFlatActor::RefreshGameData()
{
	EventRefreshGameData();
	m_nChangeStates = 0;
	ResetLocationPoint();
}

void AFlatActor::PostBeginPlay()
{
}

bool AFlatActor::IsTakeable()
{
	return true;
}

void AFlatActor::GoToInventory(AHuman* pHuman)
{
}

UFlatComponent* AFlatActor::GetFlatComponent()
{
	return FlatComponent;
}

UPrimitiveComponent* AFlatActor::GetPrimitiveComponent()
{
	return Cast<UPrimitiveComponent>(RootComponent);
}

UApplyComponent* AFlatActor::GetApplyComponent()
{
	return Cast<UApplyComponent>(FindComponentByClass(UApplyComponent::StaticClass()));
}

UElectricComponent* AFlatActor::GetElectricComponent()
{
	return Cast<UElectricComponent>(FindComponentByClass(UElectricComponent::StaticClass()));
}

UHelperComponent* AFlatActor::GetHelperComponent()
{
	return Cast<UHelperComponent>(FindComponentByClass(UHelperComponent::StaticClass()));
}

UHideHumanComponent* AFlatActor::GetHideHumanComponent()
{
	return Cast<UHideHumanComponent>(FindComponentByClass(UHideHumanComponent::StaticClass()));
}

UInteractiveComponent* AFlatActor::GetInteractiveComponent()
{
	return Cast<UInteractiveComponent>(FindComponentByClass(UInteractiveComponent::StaticClass()));
}

FVector AFlatActor::GetCenter()
{
	return GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
}

void AFlatActor::ResetLocationPoint()
{
	if (m_pLocationPoint)
	{
		m_pLocationPoint->SetActorLocation(GetActorLocation());
	}
}

void AFlatActor::PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed)
{
	PlaySound(Sound, bPlay, bNotifySosed, GetCenter());
}

void AFlatActor::PlaySound(const FSound& Sound, bool bPlay, bool bNotifySosed, const FVector& NoiseLocation)
{
	UFlatStatics::PlaySound(GetWorld(), Sound, this, bPlay, GetCenter(), bNotifySosed, NoiseLocation);
}

void AFlatActor::ClearChangeStates()
{
	m_nChangeStates = 0;
}

void AFlatActor::SetIdleUsed(int32 nUsed)
{
	m_nIdleUsed = nUsed;
}

void AFlatActor::SetInspected(bool bInspected)
{
	m_bInspected = bInspected;
}

void AFlatActor::SetIsInSosedHand(bool bInHand)
{
	m_bInSosedHand = bInHand;
	if (!bInHand)
	{
		ResetLocationPoint();
	}
}

void AFlatActor::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult && FlatComponent->Type != EFlatType::FT_Static)
	{
		*pResult = (GetActorLocation() - m_vSavedLocation[Index]).Size() < 100.0f && FlatComponent->Mode == m_eSavedMode[Index];
	}
}

void AFlatActor::OnTransformSave(int32 Index)
{
	m_vSavedLocation[Index] = GetActorLocation();
	m_rSavedRotation[Index] = GetActorRotation();
	m_eSavedMode[Index] = FlatComponent->Mode;
}

void AFlatActor::OnTransformSet(int32 Index, bool bInstant)
{
	if (FlatComponent->Type != EFlatType::FT_Static)
	{
		FlatComponent->SetMode(m_eSavedMode[Index]);
		SetActorLocation(m_vSavedLocation[Index]);
		SetActorRotation(m_rSavedRotation[Index]);
		ResetLocationPoint();
	}
}

void AFlatActor::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_vSavedLocation[i];
		Ar << m_rSavedRotation[i];
		int32 Mode = (int32)m_eSavedMode[i];
		Ar << Mode;
	}
	FVector Location = GetActorLocation();
	FRotator Rotation = GetActorRotation();
	FVector Scale = GetActorScale3D();
	Ar << Location.X << Location.Y << Location.Z;
	Ar << Rotation.Pitch << Rotation.Yaw << Rotation.Roll;
	Ar << Scale.X << Scale.Y << Scale.Z;
}

void AFlatActor::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_vSavedLocation[i];
		Ar << m_rSavedRotation[i];
		int32 Mode;
		Ar << Mode;
		m_eSavedMode[i] = (EFlatMode)Mode;
	}
	FVector Location;
	FRotator Rotation;
	FVector Scale;
	Ar << Location.X << Location.Y << Location.Z;
	Ar << Rotation.Pitch << Rotation.Yaw << Rotation.Roll;
	Ar << Scale.X << Scale.Y << Scale.Z;
	SetActorLocation(Location);
	SetActorRotation(Rotation);
	SetActorScale3D(Scale);
}

void AFlatActor::ChangeState(EChangeState State)
{
	m_nChangeStates ^= 1 << State;
}

void AFlatActor::OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit)
{
	if (GetVelocity().Size() > 100.0f && normalImpulse.Size() > 4000.0f && m_fCollideTime > 0.1f)
	{
		m_fCollideTime = 0.0f;
		PlaySound(FlatComponent->CollideSound, true, false, GetCenter());
	}
	if (AWindow* pWindow = Cast<AWindow>(pOtherActor))
	{
		pWindow->OnCrash(this, normalImpulse, hit.GetComponent());
	}
	FlatComponent->OnFlatHit.Broadcast(pOtherActor, normalImpulse, hit);
}

bool AFlatActor::IsFlying()
{
	return FlatComponent->Mode == EFlatMode::FM_Free && GetVelocity().Size() > 50.0f && FlatComponent->Type == EFlatType::FT_Physic;
}

UActionComponent* AFlatActor::GetActionComponent()
{
	return Cast<UActionComponent>(GetComponentByClass(UActionComponent::StaticClass()));
}

FVector AFlatActor::GetVariantLocation(int32 Index)
{
	return m_vSavedLocation[Index];
}

bool AFlatActor::TransformReady(int32 Index)
{
	bool bResult = true;
	OnTransformCheck(Index, &bResult);
	return bResult;
}