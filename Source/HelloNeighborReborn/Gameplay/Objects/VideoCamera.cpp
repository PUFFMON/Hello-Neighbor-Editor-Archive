// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"

AVideoCamera::AVideoCamera()
{
	m_bRenderScanner = false;
	m_fIntervalSound = 1.0f;
	m_pHuman = nullptr;
	m_pHolder = nullptr;
	m_vObservationPoint = FVector::ZeroVector;
	m_bBroken = false;
	m_bGrab = false;
	m_fTimerIntervalSound = 0.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	SmokeComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeComponent"));
	SmokeComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnHitDelegate.AddUObject(this, &AVideoCamera::OnHit);
	ScannerComponent = CreateDefaultSubobject<UScannerComponent>(TEXT("ScannerComponent"));
	ScannerComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void AVideoCamera::BeginPlay()
{
	Super::BeginPlay();
	if (ScannerComponent)
	{
		ScannerComponent->OnSeePawn.AddDynamic(this, &AVideoCamera::OnSeePawn);
	}
	if (!m_pHuman)
	{
		m_pHuman = AHuman::FindHuman();
	}
}

void AVideoCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	m_fTimerIntervalSound -= DeltaTime;
#if ENABLE_DRAW_DEBUG
	if (m_bRenderScanner && ScannerComponent && ScannerComponent->SightRadius > 0.0f)
	{
		const float fDot = 2.0f * FMath::Cos(DegToRad(90.0f - ScannerComponent->PeripheralVisionAngle));
		DrawDebugAltCone(GetWorld(), ScannerComponent->GetComponentLocation(), ScannerComponent->GetComponentRotation(), ScannerComponent->SightRadius, fDot, fDot, FColor::Orange);
	}
#endif
}

void AVideoCamera::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("AVideoCamera::Load() pJsonObject == nullptr"));
		return;
	}
	Super::Load(pJsonObject);
	JSON::GetJsonValue(pJsonObject, TEXT("ObservationPoint"), m_vObservationPoint);
	pJsonObject->TryGetBoolField(TEXT("Broken"), m_bBroken);
	pJsonObject->TryGetBoolField(TEXT("Grab"), m_bGrab);
	BreakElectricity(m_bGrab);
	FString srHolder;
	if (!m_pHolder && pJsonObject->TryGetStringField(TEXT("Holder"), srHolder))
	{
		CreateHolderCamera(m_pHolder);
		if (m_pHolder)
		{
			FVector vPos;
			JSON::GetJsonValue(pJsonObject, TEXT("HolderPosition"), vPos);
			m_pHolder->SetActorLocation(vPos);
			FRotator Rot;
			JSON::GetJsonValue(pJsonObject, TEXT("HolderRotation"), Rot);
			m_pHolder->SetActorRotation(Rot);
			if (m_bBroken)
			{
				// A broken camera stays turned the way it was hit.
				const FRotator OwnRot = GetActorRotation();
				SetObservationPoint(m_vObservationPoint);
				SetActorRotation(OwnRot);
			}
			else
			{
				SetObservationPoint(m_vObservationPoint);
			}
			ASosed* pSosed = ASosed::FindSosed();
			if (pSosed->m_pGeneralGenerator)
			{
				ElectricComponent->ConnectTo(pSosed->m_pGeneralGenerator);
			}
			ResetPositionLocationPoint();
		}
	}
	OnChangeCamera();
}

void AVideoCamera::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("AVideoCamera::Save() pJsonObject == nullptr"));
		return;
	}
	Super::Save(pJsonObject);
	if (m_pHolder)
	{
		pJsonObject->SetStringField(TEXT("Holder"), m_pHolder->GetName());
		JSON::SetJsonValue(pJsonObject, TEXT("HolderPosition"), m_pHolder->GetActorLocation());
		JSON::SetJsonValue(pJsonObject, TEXT("HolderRotation"), m_pHolder->GetActorRotation());
	}
	JSON::SetJsonValue(pJsonObject, TEXT("ObservationPoint"), m_vObservationPoint);
	pJsonObject->SetBoolField(TEXT("Broken"), m_bBroken);
	pJsonObject->SetBoolField(TEXT("Grab"), m_bGrab);
}

void AVideoCamera::SetHolder(AActor* pHolder)
{
	m_pHolder = pHolder;
}

void AVideoCamera::Grab(AActor* pGrabObject)
{
	m_bGrab = true;
	m_pHolder = nullptr;
	BreakElectricity(true);
	OnChangeCamera();
}

void AVideoCamera::OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit)
{
	AFlatActor* pFlatActor = Cast<AFlatActor>(pActor);
	if (pFlatActor && pFlatActor->GetFlatComponent()->Type == EFlatType::FT_Physic && !m_bBroken)
	{
		SetBroken(true);
		OnChangeCamera();
		FRotator rotation = GetActorRotation();
		rotation.Pitch = RandFloat(180.0f) - 90.0f;
		SetActorRotation(rotation);
		ChangeState(CS_CHANGE1);
	}
}

void AVideoCamera::OnSeePawn(APawn* pOtherPawn)
{
	if (m_bBroken || m_bGrab || m_pHuman->GetState() == EHumanState::ES_CUPBOARD || m_pHuman->GetState() == EHumanState::ES_UNDERBED)
	{
		return;
	}
	if (HasElectricity() && !m_pHuman->IsInvisibilityForScanner())
	{
		if (m_fTimerIntervalSound < 0.0f)
		{
			PlaySound(Sound, true, true, m_pHuman->GetActorLocation());
			m_fTimerIntervalSound = m_fIntervalSound;
		}
		else
		{
			PlaySound(Sound, false, true, m_pHuman->GetActorLocation());
		}
	}
}

void AVideoCamera::SetObservationPoint(const FVector& vPoint)
{
	m_vObservationPoint = vPoint;
	SetActorRotation((vPoint - GetActorLocation()).GetSafeNormal().Rotation());
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
}

void AVideoCamera::SetBroken(bool bBroken)
{
	m_bBroken = bBroken;
}
