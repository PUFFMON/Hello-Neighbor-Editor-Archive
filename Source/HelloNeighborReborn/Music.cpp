// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Music.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Weather.h"
#include "Gameplay/Sosed/Room.h"

#include "Components/CapsuleComponent.h"

AMusic::AMusic()
{
	PrimaryActorTick.bCanEverTick = true;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	RootComponent = AudioComponent;
	AudioComponent->OnAudioFinished.AddDynamic(this, &AMusic::SignOnAudioFinished);
	pSosed = nullptr;
	pHuman = nullptr;
	pWeather = nullptr;
	pNextSound = nullptr;
}

void AMusic::BeginPlay()
{
	Super::BeginPlay();
	humanState = EHS_HUMAN_HOUSE;
	channelState = ECS_SILENT;
	switchState = ESS_DONE;
	AudioComponent->SetVolumeMultiplier(0.0f);
	pSosed = ASosed::FindSosed();
	pHuman = AHuman::FindHuman();
	pWeather = AWeather::FindWeather();
	pNextSound = nullptr;
	lastLighting = -1;
	if (pHuman)
	{
		RootComponent->AttachToComponent(pHuman->GetCapsuleComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	}
}

void AMusic::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (pHuman)
	{
		if (UFlatStatics::FindRoom(pHuman->GetActorLocation()))
		{
			humanState = EHS_SOSED_HOUSE;
		}
		else if (ALogicVolume::Check(EVolumeType::VT_HumanHouse, pHuman))
		{
			humanState = EHS_HUMAN_HOUSE;
		}
		else
		{
			humanState = EHS_STREET;
		}
	}

	if (switchState == ESS_VOLUME_DOWN)
	{
		const float volume = AudioComponent->VolumeMultiplier - DeltaTime;
		if (volume > 0.0f)
		{
			AudioComponent->SetVolumeMultiplier(volume);
		}
		else
		{
			AudioComponent->SetVolumeMultiplier(1.0f);
			if (pNextSound)
			{
				AudioComponent->SetSound(pNextSound);
				AudioComponent->Play(0.0f);
				pNextSound = nullptr;
				switchState = ESS_VOLUME_UP;
			}
			else
			{
				AudioComponent->Stop();
				AudioComponent->SetSound(nullptr);
				switchState = ESS_DONE;
			}
		}
	}
	else if (switchState == ESS_VOLUME_UP)
	{
		const float volume = AudioComponent->VolumeMultiplier + DeltaTime;
		if (volume >= 1.0f)
		{
			AudioComponent->SetVolumeMultiplier(1.0f);
			switchState = ESS_DONE;
		}
		else
		{
			AudioComponent->SetVolumeMultiplier(volume);
		}
	}

	if (channelState == ESC_CATCH || channelState == ESC_TARGET)
	{
		return;
	}
	USoundCue* pWant = nullptr;
	switch (humanState)
	{
	case EHS_HUMAN_HOUSE:
		channelState = ECS_SILENT;
		break;
	case EHS_SOSED_HOUSE:
		channelState = ECS_HOUSE;
		pWant = House;
		break;
	case EHS_STREET:
		channelState = ECS_STREET;
		pWant = Street;
		break;
	}
	if (GetPotencialMusic() != pWant)
	{
		WantMusic(pWant, false);
	}
}

USoundBase* AMusic::GetPotencialMusic()
{
	return switchState == ESS_VOLUME_DOWN ? pNextSound : AudioComponent->Sound;
}

void AMusic::WantMusic(USoundCue* pSound, bool immediately)
{
	if (immediately)
	{
		pNextSound = nullptr;
		AudioComponent->SetVolumeMultiplier(1.0f);
		AudioComponent->SetSound(pSound);
		switchState = ESS_DONE;
		if (pSound)
		{
			AudioComponent->Play(0.0f);
		}
	}
	else if (!AudioComponent->Sound)
	{
		AudioComponent->SetVolumeMultiplier(0.0f);
		if (pSound)
		{
			pNextSound = nullptr;
			AudioComponent->SetSound(pSound);
			AudioComponent->Play(0.0f);
			switchState = ESS_VOLUME_UP;
		}
		else
		{
			switchState = ESS_DONE;
		}
	}
	else
	{
		pNextSound = pSound;
		switchState = ESS_VOLUME_DOWN;
	}
}

void AMusic::SignOnAudioFinished()
{
	if (channelState != ESC_CATCH)
	{
		return;
	}
	channelState = ECS_SILENT;
	if (AudioComponent->Sound)
	{
		pNextSound = nullptr;
		switchState = ESS_VOLUME_DOWN;
	}
	else
	{
		AudioComponent->SetVolumeMultiplier(0.0f);
		switchState = ESS_DONE;
	}
}

void AMusic::SetTargetMusic(USoundCue* pTargetMusic, bool silent)
{
	pNextSound = nullptr;
	channelState = pTargetMusic || silent ? ESC_TARGET : ECS_SILENT;
	AudioComponent->SetVolumeMultiplier(1.0f);
	AudioComponent->SetSound(pTargetMusic);
	switchState = ESS_DONE;
	if (pTargetMusic)
	{
		AudioComponent->Play(0.0f);
	}
}

void AMusic::OnCatch()
{
	WantMusic(Catch, true);
	channelState = ESC_CATCH;
}

AMusic* AMusic::FindMusic()
{
	for (TObjectIterator<AMusic> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			return *it;
		}
	}
	return nullptr;
}
