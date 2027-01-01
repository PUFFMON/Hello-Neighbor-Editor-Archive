// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/TV.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ATV::ATV()
{
	m_fNotifyTimer = 0.5f;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ATV::BeginPlay()
{
	Super::BeginPlay();
	AudioComponent->SetSound(Sound.Sound);
}

void ATV::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (m_eState == ETumblerState::TUMBLER_ON && m_bHumanChangeState && HasElectricity() && !GetIgnoreLoopSound())
	{
		m_fNotifyTimer -= DeltaTime;
		if (m_fNotifyTimer <= 0.0f)
		{
			m_fNotifyTimer = 0.5f;
			PlaySound(Sound, false, true);
		}
	}
}

void ATV::ChangeConnection()
{
	Super::ChangeConnection();
	if (HasElectricity())
	{
		m_fNotifyTimer = RandFloat(0.5f);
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
