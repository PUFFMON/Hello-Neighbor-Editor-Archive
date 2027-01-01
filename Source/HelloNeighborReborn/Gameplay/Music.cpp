#include "HelloNeighborReborn.h"
#include "Gameplay/Music.h"
#include "Components/CapsuleComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Room.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Weather.h"

AMusic::AMusic()
{
	PrimaryActorTick.bCanEverTick = true;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	RootComponent = AudioComponent;
	FScriptDelegate Delegate;
	Delegate.BindUFunction(this, TEXT("SignOnAudioFinished"));
	AudioComponent->OnAudioFinished.Add(Delegate);
}

void AMusic::BeginPlay()
{
	Super::BeginPlay();

	m_eAmbience = EMusicAmbience::HumanHouse;
	m_nTrack = 0;
	m_nFade = 2;
	AudioComponent->SetVolumeMultiplier(0.0f);
	m_pSosed = ASosed::FindSosed();
	m_pHuman = AHuman::FindHuman();
	m_pWeather = AWeather::FindWeather();
	m_pNextSound = NULL;
	m_nLighting = -1;
	if (m_pHuman)
	{
		RootComponent->AttachToComponent(m_pHuman->GetCapsuleComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	}
}

AMusic* AMusic::FindMusic()
{
	for (TGameObjectIterator<AMusic> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			return *It;
		}
	}
	return NULL;
}

void AMusic::SetTargetMusic(USoundCue* pTargetMusic, bool silent)
{
	m_pNextSound = NULL;
	if (pTargetMusic)
	{
		m_nTrack = 4;
		AudioComponent->SetVolumeMultiplier(1.0f);
		AudioComponent->SetSound(pTargetMusic);
		m_nFade = 2;
		AudioComponent->Play();
	}
	else
	{
		m_nTrack = silent ? 4 : 0;
		AudioComponent->SetVolumeMultiplier(1.0f);
		AudioComponent->SetSound(NULL);
		m_nFade = 2;
	}
}

void AMusic::UpdateSound(USoundBase* NewSound, bool bImmediately)
{
	if (!bImmediately)
	{
		if (!AudioComponent->Sound && !NewSound)
		{
			AudioComponent->SetVolumeMultiplier(0.0f);
			m_nFade = 2;
		}
		else if (AudioComponent->Sound)
		{
			// the playing music fades out first
			m_pNextSound = NewSound;
			m_nFade = 1;
		}
		else
		{
			m_pNextSound = NULL;
			AudioComponent->SetVolumeMultiplier(0.0f);
			AudioComponent->SetSound(NewSound);
			AudioComponent->Play();
			m_nFade = 0;
		}
	}
	else
	{
		m_pNextSound = NULL;
		AudioComponent->SetVolumeMultiplier(1.0f);
		AudioComponent->SetSound(NewSound);
		m_nFade = 2;
		if (NewSound)
		{
			AudioComponent->Play();
		}
	}
}

void AMusic::SignOnAudioFinished()
{
	if (m_nTrack == 3)
	{
		m_nTrack = 0;
		UpdateSound(NULL, false);
	}
}

void AMusic::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_pHuman)
	{
		if (ARoom::FindRoom(m_pHuman->GetActorLocation()))
		{
			m_eAmbience = EMusicAmbience::SosedHouse;
		}
		else
		{
			m_eAmbience = ALogicVolume::Check(EVolumeType::VT_HumanHouse, m_pHuman) ? EMusicAmbience::HumanHouse : EMusicAmbience::Outside;
		}
	}
	// the fades take a second
	if (m_nFade == 1)
	{
		float fVolume = AudioComponent->VolumeMultiplier - DeltaSeconds;
		if (fVolume <= 0.0f)
		{
			AudioComponent->SetVolumeMultiplier(1.0f);
			if (m_pNextSound)
			{
				AudioComponent->SetSound(m_pNextSound);
				AudioComponent->Play();
				m_pNextSound = NULL;
				m_nFade = 0;
			}
			else
			{
				AudioComponent->Stop();
				AudioComponent->SetSound(NULL);
				m_nFade = 2;
			}
		}
		else
		{
			AudioComponent->SetVolumeMultiplier(fVolume);
		}
	}
	else if (m_nFade == 0)
	{
		float fVolume = DeltaSeconds + AudioComponent->VolumeMultiplier;
		if (fVolume >= 1.0f)
		{
			AudioComponent->SetVolumeMultiplier(1.0f);
			m_nFade = 2;
		}
		else
		{
			AudioComponent->SetVolumeMultiplier(fVolume);
		}
	}
	if (m_nTrack == 3 || m_nTrack == 4)
	{
		return;
	}
	if (m_eAmbience == EMusicAmbience::HumanHouse)
	{
		m_nTrack = 0;
		if (GetTargetSound())
		{
			UpdateSound(NULL, false);
		}
	}
	else if (m_eAmbience == EMusicAmbience::SosedHouse)
	{
		m_nTrack = 1;
		if (GetTargetSound() != House)
		{
			UpdateSound(House, false);
		}
	}
	else if (m_eAmbience == EMusicAmbience::Outside)
	{
		m_nTrack = 2;
		if (GetTargetSound() != Street)
		{
			UpdateSound(Street, false);
		}
	}
}
