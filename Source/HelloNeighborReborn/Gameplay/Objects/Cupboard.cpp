#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ACupboard::ACupboard()
	: Part1DeltaCloseRotation(FRotator::ZeroRotator)
	, Part2DeltaCloseRotation(FRotator::ZeroRotator)
	, m_nHideState(0)
	, m_fHideAlpha(1.0f)
{
	m_bHidden[0] = m_bHidden[1] = false;
	PrimaryActorTick.bCanEverTick = true;
	ActionComponent->OnAction.Unbind();
	ActionComponent->OnAction.BindUObject(this, &ACupboard::OnCupboardAction);
}

void ACupboard::BeginPlay()
{
	Super::BeginPlay();
	m_bHidden[0] = m_nHideState != 0;
	m_bHidden[1] = m_nHideState != 0;
	m_nHideState = 0;
}

void ACupboard::OnCupboardAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (!pHuman || pHuman->GetState() != 0)
	{
		return;
	}
	FVector vTo = pHuman->GetActorLocation() - GetActorLocation();
	vTo.Z = 0.0f;
	vTo = vTo.GetSafeNormal();
	const FVector vFront = FRotator(0.0f, GetActorRotation().Yaw + 90.0f, 0.0f).Vector();
	if (FMath::Acos(FVector::DotProduct(vTo, vFront)) <= PI / 4.0f)
	{
		pHuman->CupboardHide(this);
	}
}

void ACupboard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nHideState != 1 && m_nHideState != 2)
	{
		return;
	}
	const float fTime = FMath::Max(Part1Data.OpenTime, KINDA_SMALL_NUMBER);
	if (m_nHideState == 1)
	{
		m_fHideAlpha -= DeltaSeconds / fTime;
		if (m_fHideAlpha <= 0.0f)
		{
			m_fHideAlpha = 0.0f;
			m_nHideState = 3;
		}
	}
	else
	{
		m_fHideAlpha += DeltaSeconds / fTime;
		if (m_fHideAlpha >= 1.0f)
		{
			m_fHideAlpha = 1.0f;
			m_nHideState = 0;
		}
	}
	for (int32 i = 0; i < FMath::Min(GetPartsCount(), 2); i++)
	{
		const FRotator& Close = i == 0 ? Part1DeltaCloseRotation : Part2DeltaCloseRotation;
		const FRotator R = ((m_rStartRotation[i] + Close) * (1.0f - m_fHideAlpha) + (m_rStartRotation[i] + GetPartData(i)->DeltaRotation) * m_fHideAlpha).Clamp();
		GetPart(i)->SetRelativeRotation(R);
	}
}

EDoorState ACupboard::GetDoorState()
{
	switch (m_nHideState)
	{
	case 1: return EDoorState::DS_CLOSING;
	case 2: return EDoorState::DS_OPENING;
	case 3: return EDoorState::DS_CLOSE;
	default: return IsOpen() ? EDoorState::DS_OPEN : (IsClosed() ? EDoorState::DS_CLOSE : EDoorState::DS_OPENING);
	}
}

void ACupboard::SetDoorState(EDoorState State)
{
	if (State == EDoorState::DS_CLOSING || State == EDoorState::DS_CLOSE)
	{
		m_nHideState = 1;
	}
	else if (m_nHideState != 0)
	{
		m_nHideState = 2;
	}
	else
	{
		Open();
	}
}
