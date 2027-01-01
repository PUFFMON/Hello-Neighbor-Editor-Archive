#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ATumbler::ATumbler()
	: m_pNotifier(nullptr)
{
	m_eState = ETumblerState::TUMBLER_ON;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ATumbler::OnAction);
}

void ATumbler::BeginPlay()
{
	Super::BeginPlay();

	switch (m_eState)
	{
	case ETumblerState::TUMBLER_ON:
		BlockElectricity(false);
		break;
	case ETumblerState::TUMBLER_OFF:
		SetInspected(false);
		BlockElectricity(true);
		break;
	default:
		return;
	}
	if (m_bByHuman)
	{
		ChangeState(CS_CHANGE1);
	}
	ChangeConnection();
}

void ATumbler::ChangeConnection()
{
	Super::ChangeConnection();
	AElectric* pNotifier = FindNotifier();
	if (pNotifier)
	{
		ChangeState(CS_CHANGE2);
		m_pNotifier = pNotifier;
	}
	else
	{
		m_pNotifier = nullptr;
	}
}

void ATumbler::ChangeTumblerState()
{
}

void ATumbler::NeighborToggle()
{
	m_bByHuman = false;
	switch (m_eState)
	{
	case ETumblerState::TUMBLER_ON:
		SetTumblerState(ETumblerState::TUMBLER_OFF);
		break;
	case ETumblerState::TUMBLER_OFF:
		SetTumblerState(ETumblerState::TUMBLER_ON);
		break;
	}
	ClearChangeStates();
}

void ATumbler::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	m_bByHuman = Cast<AHuman>(pActor) != nullptr;
	OnEventAction(pActor, pComponent);
}

bool ATumbler::IsActionComponent(UPrimitiveComponent* pComponent)
{
	bool bResult = true;
	OnIsActionComponent(pComponent, bResult);
	return bResult;
}

ETumblerState ATumbler::GetTumblerState() const
{
	return m_eState;
}

void ATumbler::SetTumblerState(ETumblerState State)
{
	if (m_eState != State)
	{
		m_eState = State;
		ChangeTumblerState();
		OnChangeTumblerState(m_eState);
		switch (m_eState)
		{
		case ETumblerState::TUMBLER_ON:
			PlaySound(m_SoundOn, true, m_bByHuman);
			BlockElectricity(false);
			break;
		case ETumblerState::TUMBLER_OFF:
			PlaySound(m_SoundOff, true, m_bByHuman);
			SetInspected(false);
			BlockElectricity(true);
			break;
		default:
			return;
		}
		if (m_bByHuman)
		{
			ChangeState(CS_CHANGE1);
		}
		ChangeConnection();
	}
}
