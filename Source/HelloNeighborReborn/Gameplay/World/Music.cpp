// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/World/Music.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Tasks/SosedTask.h"
#include "Gameplay/World/Weather.h"

AMusic::AMusic()
{
	PrimaryActorTick.bCanEverTick = true;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	RootComponent = AudioComponent;
	AudioComponent->OnAudioFinished.AddDynamic(this, &AMusic::SignOnAudioFinished);
}

void AMusic::BeginPlay()
{
	Super::BeginPlay();
	Place = MP_HumanHouse;
	Fade = MF_None;
	AudioComponent->SetVolumeMultiplier(0.0f);
	Sosed = ASosed::Get();
	Human = AHuman::Get();
	Weather = FindFirstActor<AWeather>();
	Pending = nullptr;
	LastWeather = -1;
}

void AMusic::SignOnAudioFinished()
{
	if (Type == MT_Once)
	{
		Type = MT_None;
		if (!AudioComponent->Sound)
		{
			AudioComponent->SetVolumeMultiplier(0.0f);
			Fade = MF_None;
		}
		else
		{
			Pending = nullptr;
			Fade = MF_Out;
		}
	}
}

void AMusic::StartEnding()
{
	Type = MT_Ending;
	Pending = nullptr;
	AudioComponent->SetVolumeMultiplier(1.0f);
	AudioComponent->SetSound(nullptr);
	Fade = MF_None;
}

void AMusic::TickFade(float DeltaSeconds)
{
	if (Fade == MF_Out)
	{
		const float Volume = AudioComponent->VolumeMultiplier - DeltaSeconds;
		AudioComponent->SetVolumeMultiplier(Volume);
		if (Volume <= 0.0f)
		{
			AudioComponent->SetVolumeMultiplier(1.0f);
			if (Pending)
			{
				// Starts with the full volume; only the old sound really fades
				AudioComponent->SetSound(Pending);
				AudioComponent->Play(0.0f);
				Pending = nullptr;
				Fade = MF_In;
			}
			else
			{
				AudioComponent->Stop();
				AudioComponent->SetSound(nullptr);
				Fade = MF_None;
			}
		}
	}
	else if (Fade == MF_In)
	{
		const float Volume = FMath::Min(AudioComponent->VolumeMultiplier + DeltaSeconds, 1.0f);
		AudioComponent->SetVolumeMultiplier(Volume);
		if (Volume >= 1.0f)
		{
			Fade = MF_None;
		}
	}
}

void AMusic::Switch(EMusicType NewType, USoundBase* Sound, bool bInstant)
{
	Type = NewType;
	if (Sound == (Fade == MF_Out ? Pending : AudioComponent->Sound))
	{
		return;
	}

	if (bInstant)
	{
		Pending = nullptr;
		AudioComponent->SetVolumeMultiplier(1.0f);
		AudioComponent->SetSound(Sound);
		Fade = MF_None;
		if (Sound)
		{
			AudioComponent->Play(0.0f);
		}
	}
	else if (AudioComponent->Sound)
	{
		Pending = Sound;
		Fade = MF_Out;
	}
	else if (Sound)
	{
		Pending = nullptr;
		AudioComponent->SetVolumeMultiplier(0.0f);
		AudioComponent->SetSound(Sound);
		AudioComponent->Play(0.0f);
		Fade = MF_In;
	}
	else
	{
		AudioComponent->SetVolumeMultiplier(0.0f);
		Fade = MF_None;
	}
}

bool AMusic::IsSosedClose() const
{
	return (Sosed->GetActorLocation() - Human->GetActorLocation()).Size2D() <= 1000.0f || Sosed->GetHumanVisibility(false) != 0.0f;
}

void AMusic::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Sosed)
	{
		Sosed = ASosed::Get();
	}
	if (!Human)
	{
		Human = AHuman::Get();
	}

	TickFade(DeltaSeconds);
	if (Type == MT_Once || Type == MT_Ending)
	{
		return;
	}

	if (Sosed && Human)
	{
		const int32 TaskType = Sosed->RootTask->FindType();
		if (TaskType == 3)
		{
			Switch(MT_Attack, Attack, true);
			return;
		}
		if (TaskType == 2 && IsSosedClose())
		{
			Switch(MT_Hunt, Hunt, false);
			return;
		}
		if ((TaskType == 1 || TaskType == 4) && IsSosedClose())
		{
			Switch(MT_Idle, Idle, false);
			return;
		}
	}

	if (Place == MP_HumanHouse)
	{
		Switch(MT_None, nullptr, false);
	}
	else if (Place == MP_SosedHouse)
	{
		Switch(MT_House, House, false);
	}
	else if (Weather && (LastWeather != Weather->Number || Type < MT_Night || Type > MT_Evening))
	{
		LastWeather = Weather->Number;
		switch (LastWeather)
		{
		case 0: Switch(MT_Night, Night, false); break;
		case 1: Switch(MT_Morning, Morning, false); break;
		case 2: Switch(MT_Day, Day, false); break;
		default: Switch(MT_Evening, Evening, false); break;
		}
	}
}
