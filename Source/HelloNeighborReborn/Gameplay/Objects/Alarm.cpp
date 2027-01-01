// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Alarm.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AAlarm::AAlarm()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachTo(StaticMeshComponent);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;

	InteractiveComponent->OnInteractOn.BindUObject(this, &AAlarm::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &AAlarm::OnInteract);
}

void AAlarm::OnInteract(AActor* User)
{
	bBySosed = User && User->IsA(ASosed::StaticClass());
	if (InteractiveComponent->bInteract)
	{
		AudioComponent->SetSound(TickTockSound.Sound);
		AudioComponent->Play();
		Time = 15.0f;
		State = AS_Ticking;
	}
	else
	{
		State = AS_Off;
		AudioComponent->Stop();
	}
}

void AAlarm::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == AS_Ticking)
	{
		Time -= DeltaSeconds;
		if (Time < 0.0f)
		{
			AudioComponent->SetSound(AlarmSound.Sound);
			AudioComponent->Play();
			Time = 15.0f;
			State = AS_Ringing;
			SoundTime = FMath::FRand() * 0.5f;
		}
	}
	else if (State == AS_Ringing)
	{
		if (!bBySosed)
		{
			SoundTime += DeltaSeconds;
			if (SoundTime >= 1.0f)
			{
				PlayItemSound(this, AlarmSound, false, true);
				SoundTime = 0.0f;
			}
		}
		Time -= DeltaSeconds;
		if (Time < 0.0f)
		{
			InteractiveComponent->SetInteract(nullptr, false);
		}
	}
}
