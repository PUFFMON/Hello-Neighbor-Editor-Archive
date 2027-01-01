#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "EngineUtils.h"

ACamera::ACamera()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	HelperComponent->OnTransformSave.AddUObject(this, &ACamera::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ACamera::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ACamera::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ACamera::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ACamera::OnReadState);
	SmokeComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeComponent"));
	SmokeComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnFlatHit.AddUObject(this, &ACamera::OnHit);
	FlatComponent->OnModeChanged.AddUObject(this, &ACamera::OnChangeMode);
	m_bPowered = true;
}

void ACamera::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_eState = CS_Idle;
	UpdateState();
	OnTransformSave(0);
	m_bPowered = true;
	UpdateState();
}

void ACamera::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (StaticMeshComponent->GetMaterial(1) == MaterialOn)
	{
		FVector EyeLocation = GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + m_vDirection * 25.0f;
		m_fTimer += DeltaSeconds;
		if (m_fTimer >= 0.14f)
		{
			m_fTimer = fmodf(m_fTimer, 0.14f);
			if (GetWorld() && GetWorld()->GetNetMode() != NM_Standalone)
			{
				TArray<AActor*> IgnoreAll;
				IgnoreAll.Add(this);
				bool bSeeAny = false;
				for (TActorIterator<AHuman> It(GetWorld()); It; ++It)
				{
					if (!It->GetController() || It->GetState() == 4) continue;
					if (It->CalcVisibility(EyeLocation, m_vDirection, 2000.0f, 90.0f, 90.0f, IgnoreAll) > 0.5f)
					{
						bSeeAny = true;
						if (!m_bSeeHuman)
						{
							PlaySound(Sound, true, true, It->GetActorLocation());
						}
						break;
					}
				}
				m_bSeeHuman = bSeeAny;
				return;
			}
			if (!m_pHuman)
			{
				m_pHuman = AHuman::FindHuman();
				if (!m_pHuman)
				{
					return;
				}
			}
			TArray<AActor*> Ignore;
			Ignore.Add(this);
			if (m_pHuman->CalcVisibility(EyeLocation, m_vDirection, 2000.0f, 90.0f, 90.0f, Ignore) <= 0.5f)
			{
				m_bSeeHuman = false;
			}
			else if (!m_bSeeHuman)
			{
				m_bSeeHuman = true;
				PlaySound(Sound, true, true, m_pHuman->GetActorLocation());
			}
		}
	}
}

void ACamera::Hang(const FVector& Direction)
{
	m_vDirection = Direction;
	m_vDirection.Z = -0.2f;
	m_vDirection.Normalize();
	m_bSeeHuman = false;
	m_fTimer = FMath::FRand() * 0.14f;
	SetActorRotation(FRotator(0.0f, m_vDirection.ToOrientationRotator().Yaw - 90.0f, 0.0f));
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	m_eState = CS_Hung;
	ElectricComponent->m_bEnabled = true;
	UpdateState();
}

void ACamera::HangTo(const FVector& Point)
{
	Hang((Point - GetActorLocation()).GetSafeNormal());
}

void ACamera::UpdateState()
{
	if (!MaterialOn)
	{
		MaterialOn = StaticMeshComponent->GetMaterial(1);
	}
	StaticMeshComponent->SetMaterial(1, (m_bForcePower || (ElectricComponent->m_bEnabled && ElectricComponent->IsGenerator())) && m_eState == CS_Hung && m_bPowered ? MaterialOn : MaterialOff);
	if (ElectricComponent->m_bEnabled && ElectricComponent->IsGenerator() && m_eState == CS_Broken)
	{
		SmokeComponent->Activate();
	}
	else
	{
		SmokeComponent->Deactivate();
	}
}

void ACamera::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	AFlatActor* pFlat = Cast<AFlatActor>(pOther);
	if (pFlat && pFlat->FlatComponent->Type == EFlatType::FT_Physic && m_eState != CS_Broken)
	{
		m_eState = CS_Broken;
		UpdateState();
	}
}

void ACamera::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (HasElectricity() && NewMode != EFlatMode::FM_Fixed)
	{
		ElectricComponent->m_bEnabled = false;
	}
}

void ACamera::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_eSavedState[Index] == m_eState && m_vSavedDirection[Index] == m_vDirection;
	}
}

void ACamera::OnTransformSave(int32 Index)
{
	m_eSavedState[Index] = m_eState;
	m_vSavedDirection[Index] = m_vDirection;
}

void ACamera::OnTransformSet(int32 Index, bool bInstant)
{
	if (m_eSavedState[Index] == CS_Hung)
	{
		Hang(m_vSavedDirection[Index]);
	}
	else if (m_eSavedState[Index] == CS_Idle)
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

void ACamera::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		int32 State = m_eSavedState[i];
		Ar << State;
		Ar << m_vSavedDirection[i];
	}
}

void ACamera::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		int32 State;
		Ar << State;
		m_eSavedState[i] = (ECameraState)State;
		Ar << m_vSavedDirection[i];
	}
}