#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Alarm.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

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
	InteractiveComponent->OnInteract.BindUObject(this, &AAlarm::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &AAlarm::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AAlarm::BeginPlay()
{
	Super::BeginPlay();
	m_nState = 0;
}

void AAlarm::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 1)
	{
		m_fTime -= DeltaSeconds;
		if (m_fTime < 0.0f)
		{
			m_nState = 2;
			AudioComponent->SetSound(AlarmSound.Sound);
			AudioComponent->Play();
			m_fTime = 15.0f;
			m_nState = 2;
			m_fNoiseTimer = FMath::FRand() * 0.5f;
		}
	}
	else if (m_nState == 2)
	{
		if (!m_bBySosed)
		{
			m_fNoiseTimer += DeltaSeconds;
			if (m_fNoiseTimer >= 1.0f)
			{
				PlaySound(AlarmSound, false, true);
				m_fNoiseTimer = 0.0f;
			}
		}
		m_fTime -= DeltaSeconds;
		if (m_fTime < 0.0f && InteractiveComponent->bInteract)
		{
			InteractiveComponent->bInteract = false;
			InteractiveComponent->OnInteractEnd.ExecuteIfBound(nullptr);
		}
	}
}

void AAlarm::OnInteractChanged(AActor* pActor)
{
	m_bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
	if (!InteractiveComponent->bInteract)
	{
		m_nState = 0;
		AudioComponent->Stop();
		return;
	}
	AudioComponent->SetSound(TickTockSound.Sound);
	AudioComponent->Play();
	m_fTime = 15.0f;
	m_nState = 1;
}