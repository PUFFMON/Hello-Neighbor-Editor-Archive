// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

ACupboard::ACupboard()
{
	m_eState = EDoorState::DS_CLOSE;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	HidePoint = CreateDefaultSubobject<USceneComponent>(TEXT("HidePoint"));
	HidePoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ACupboard::RefreshGameData()
{
	SetDoorState(EDoorState::DS_CLOSING);
	Super::RefreshGameData();
}

void ACupboard::SetDoorState(EDoorState State)
{
	if (m_eState == State)
	{
		return;
	}
	m_eState = State;
	OnChangeDoorState(State);
	if (m_eState == EDoorState::DS_OPENING)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpen.Sound, GetActorLocation());
	}
	else if (m_eState == EDoorState::DS_CLOSING)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundClose.Sound, GetActorLocation());
	}
}

void ACupboard::OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent)
{
	if (IsActionComponent(pSpecialComponent))
	{
		AHuman* pHuman = Cast<AHuman>(pActionMaker);
		if (pHuman && !pHuman->GetDragObject())
		{
			pHuman->Cupboard(this);
		}
		Super::OnAction(pActionMaker, pSpecialComponent);
	}
}
