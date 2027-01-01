// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ATumbler::ATumbler()
{
	m_eState = ETumblerState::TUMBLER_ON;
	m_pElectricityChangeObject = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
}

void ATumbler::BeginPlay()
{
	Super::BeginPlay();
	UpdateData(false);
}

void ATumbler::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ATumbler::Load() pJsonObject == nullptr"));
		return;
	}
	Super::Load(pJsonObject);
	int32 nState = 0;
	pJsonObject->TryGetNumberField(TEXT("TumblerState"), nState);
	if ((ETumblerState)nState != m_eState)
	{
		m_eState = (ETumblerState)nState;
		ChangeTumblerState(m_eState);
		OnChangeTumblerState(m_eState);
		UpdateData(false);
	}
}

void ATumbler::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ATumbler::Save() pJsonObject == nullptr"));
		return;
	}
	Super::Save(pJsonObject);
	pJsonObject->SetNumberField(TEXT("TumblerState"), (int32)m_eState);
}

void ATumbler::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	m_bHumanChangeState = Cast<AHuman>(pActionMaker) != nullptr;
	Super::OnAction(pActionMaker, SpecialComponent);
}

void ATumbler::ChangeConnection()
{
	Super::ChangeConnection();
	AFlatActor* pActor = FindHumanChangeActor();
	if (pActor)
	{
		ChangeState(CS_CHANGE2);
		m_pElectricityChangeObject = pActor;
	}
	else
	{
		m_pElectricityChangeObject = nullptr;
	}
}

void ATumbler::SetTumblerState(ETumblerState State)
{
	if (m_eState != State)
	{
		m_eState = State;
		ChangeTumblerState(State);
		OnChangeTumblerState(m_eState);
		UpdateData(true);
	}
}

void ATumbler::NeighborChangeTumblerState()
{
	m_bHumanChangeState = false;
	switch (m_eState)
	{
	case ETumblerState::TUMBLER_ON:
		SetTumblerState(ETumblerState::TUMBLER_OFF);
		break;
	case ETumblerState::TUMBLER_OFF:
		SetTumblerState(ETumblerState::TUMBLER_ON);
		break;
	}
	ClearState();
}

void ATumbler::UpdateData(bool bWithSound)
{
	switch (m_eState)
	{
	case ETumblerState::TUMBLER_ON:
		if (bWithSound)
		{
			PlaySound(m_SoundOn, true, m_bHumanChangeState, GetCenter());
		}
		BreakElectricity(false);
		break;
	case ETumblerState::TUMBLER_OFF:
		if (bWithSound)
		{
			PlaySound(m_SoundOff, true, m_bHumanChangeState, GetCenter());
		}
		SetIgnoreLoopSound(false);
		BreakElectricity(true);
		break;
	default:
		return;
	}
	if (m_bHumanChangeState)
	{
		ChangeState(CS_CHANGE1);
	}
	ChangeConnection();
}
