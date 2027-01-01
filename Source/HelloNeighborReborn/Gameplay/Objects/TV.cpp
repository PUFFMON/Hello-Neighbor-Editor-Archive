#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/TV.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ATV::ATV()
	: m_fTimer(0.5f)
{
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ATV::BeginPlay()
{
	Super::BeginPlay();
	AudioComponent->SetSound(Sound.Sound);
}

void ATV::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_eState == ETumblerState::TUMBLER_ON && m_bByHuman && HasElectricity() && !m_bInspected)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_fTimer = 0.5f;
			PlaySound(Sound, false, true);
		}
	}
}

void ATV::ChangeConnection()
{
	Super::ChangeConnection();
	if (HasElectricity())
	{
		m_fTimer = UFlatStatics::Random(0.5f);
		if (m_eState == ETumblerState::TUMBLER_ON)
		{
			AudioComponent->Play();
		}
	}
	else if (m_eState == ETumblerState::TUMBLER_OFF)
	{
		AudioComponent->Stop();
	}
}
