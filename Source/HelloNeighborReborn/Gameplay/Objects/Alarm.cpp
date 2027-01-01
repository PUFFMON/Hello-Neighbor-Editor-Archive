// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Alarm.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AAlarm::AAlarm()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &AAlarm::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &AAlarm::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AAlarm::BeginPlay()
{
	Super::BeginPlay();
	state = ES_NONE;
}

void AAlarm::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_WAIT)
	{
		timer -= DeltaTime;
		if (timer < 0.0f)
		{
			state = ES_ALARM;
			AudioComponent->SetSound(AlarmSound.Sound);
			AudioComponent->Play();
			timer = 15.0f;
			state = ES_ALARM;
			repeatSoundTimer = RandFloat(0.5f);
		}
	}
	else if (state == ES_ALARM)
	{
		if (!switchBySosed)
		{
			repeatSoundTimer += DeltaTime;
			if (repeatSoundTimer >= 1.0f)
			{
				PlaySound(AlarmSound, false, true);
				repeatSoundTimer = 0.0f;
			}
		}
		timer -= DeltaTime;
		if (timer < 0.0f)
		{
			InteractiveComponent->SetInteract(nullptr, false);
		}
	}
}

void AAlarm::OnInteractChange(AActor* pInteractMaker)
{
	switchBySosed = pInteractMaker && pInteractMaker->IsA<ASosed>();
	if (InteractiveComponent->bInteract)
	{
		AudioComponent->SetSound(TickTockSound.Sound);
		AudioComponent->Play();
		timer = 15.0f;
		state = ES_WAIT;
	}
	else
	{
		state = ES_NONE;
		AudioComponent->Stop();
	}
}
