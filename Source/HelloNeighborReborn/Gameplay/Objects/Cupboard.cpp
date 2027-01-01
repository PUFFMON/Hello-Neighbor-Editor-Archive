#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ACupboard::ACupboard()
	: m_eState(EDoorState::DS_CLOSE)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Casing"));
	RootComponent = StaticMeshComponent;
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ACupboard::OnAction);
}

void ACupboard::BeginPlay()
{
	Super::BeginPlay();
}

void ACupboard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ACupboard::RefreshGameData()
{
	SetDoorState(EDoorState::DS_CLOSING);
}

void ACupboard::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (IsActionComponent(pComponent))
	{
		AHuman* pHuman = Cast<AHuman>(pActor);
		if (pHuman && pHuman->m_nHideState == 0)
		{
			pHuman->CupboardHide(this);
		}
		OnEventAction(pActor, pComponent);
	}
}

void ACupboard::SetDoorState(EDoorState State)
{
	if (m_eState == State)
	{
		return;
	}
	m_eState = State;
	OnChangeDoorState(State);
	switch (m_eState)
	{
	case EDoorState::DS_CLOSING:
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundClose.Sound, GetActorLocation());
		break;
	case EDoorState::DS_OPENING:
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpen.Sound, GetActorLocation());
		break;
	}
}

bool ACupboard::IsActionComponent(UPrimitiveComponent* pComponent)
{
	bool bResult = true;
	OnIsActionComponent(pComponent, bResult);
	return bResult;
}