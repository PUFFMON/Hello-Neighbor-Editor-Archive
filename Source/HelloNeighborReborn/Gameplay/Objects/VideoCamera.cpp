#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"

AVideoCamera::AVideoCamera()
{
	m_bRenderScanner = false;
	m_fIntervalSound = 1.0f;
	m_pHuman = NULL;
	m_pHolderCamera = NULL;
	m_vPoint = FVector::ZeroVector;
	m_bBroken = false;
	m_bTaken = false;
	m_fSoundTime = 0.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	HelperComponent->OnTransformSave.AddUObject(this, &AVideoCamera::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AVideoCamera::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AVideoCamera::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AVideoCamera::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AVideoCamera::OnReadState);
	SmokeComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeComponent"));
	SmokeComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnFlatHit.AddUObject(this, &AVideoCamera::OnHit);
	FlatComponent->OnModeChanged.AddUObject(this, &AVideoCamera::OnChangeMode);
	ScannerComponent = CreateDefaultSubobject<UScannerComponent>(TEXT("ScannerComponent"));
	ScannerComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void AVideoCamera::BeginPlay()
{
	AElectric::BeginPlay();
	m_eState = CS_Idle;
	UpdateState();
	OnTransformSave(0);
	if (ScannerComponent)
	{
		ScannerComponent->OnSeePawn.AddDynamic(this, &AVideoCamera::OnSeePawn);
	}
	if (!m_pHuman)
	{
		m_pHuman = AHuman::FindHuman();
	}
}

void AVideoCamera::Tick(float DeltaSeconds)
{
	AElectric::Tick(DeltaSeconds);
	m_fSoundTime -= DeltaSeconds;
}

void AVideoCamera::GoToInventory(AHuman* pHuman)
{
	m_bTaken = true;
	OnChangeCamera();
}

void AVideoCamera::SetPoint(const FVector& Point)
{
	m_vPoint = Point;
	SetActorRotation((m_vPoint - GetActorLocation()).GetSafeNormal().ToOrientationRotator());
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	m_eState = CS_Hung;
	ElectricComponent->SetLight(true);
	UpdateState();
}

void AVideoCamera::Rehang()
{
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	m_eState = CS_Hung;
	ElectricComponent->SetLight(true);
	UpdateState();
}

void AVideoCamera::UpdateState()
{
	if (ElectricComponent->IsElectricity() && m_eState == CS_Broken)
	{
		SmokeComponent->Activate();
	}
	else
	{
		SmokeComponent->Deactivate();
	}
}

void AVideoCamera::OnSeePawn(APawn* pOtherPawn)
{
	if (!m_bBroken && !m_bTaken && m_pHuman->GetState() != 2 && m_pHuman->GetState() != 3 && HasElectricity())
	{
		if (m_fSoundTime < 0.0f)
		{
			PlaySound(Sound, true, true, m_pHuman->GetActorLocation());
			m_fSoundTime = m_fIntervalSound;
		}
		else
		{
			PlaySound(Sound, false, true, m_pHuman->GetActorLocation());
		}
	}
}

void AVideoCamera::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	AFlatActor* pFlat = Cast<AFlatActor>(pOther);
	if (pFlat && pFlat->GetFlatComponent()->Type == EFlatType::FT_Physic && !m_bBroken)
	{
		m_eState = CS_Broken;
		UpdateState();
		m_bBroken = true;
		OnChangeCamera();
		// it falls tilted
		FRotator Rotation = GetActorRotation();
		Rotation.Pitch = FMath::FRand() * 180.0f - 90.0f;
		SetActorRotation(Rotation);
		SmokeComponent->Activate();
		ChangeState(CS_CHANGE1);
	}
}

void AVideoCamera::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (HasElectricity() && NewMode != EFlatMode::FM_Fixed)
	{
		ElectricComponent->SetLight(false);
	}
}

void AVideoCamera::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_eSavedState[Index] == m_eState && m_vSavedDirection[Index] == m_vDirection;
	}
}

void AVideoCamera::OnTransformSave(int32 Index)
{
	m_eSavedState[Index] = m_eState;
	m_vSavedDirection[Index] = m_vDirection;
}

void AVideoCamera::OnTransformSet(int32 Index, bool bInstant)
{
	if (m_eSavedState[Index] == CS_Hung)
	{
		return;
	}
	if (m_eSavedState[Index] == CS_Idle)
	{
		m_eState = CS_Idle;
		UpdateState();
	}
	else
	{
		m_eState = CS_Broken;
		UpdateState();
	}
}

void AVideoCamera::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		int32 State = m_eSavedState[i];
		Ar << State;
		Ar << m_vSavedDirection[i];
	}
}

void AVideoCamera::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		int32 State;
		Ar << State;
		m_eSavedState[i] = (ECameraState)State;
		Ar << m_vSavedDirection[i];
	}
}
