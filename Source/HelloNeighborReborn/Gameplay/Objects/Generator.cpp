#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Generator.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AGenerator::AGenerator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void AGenerator::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_bPlaying = false;
}

void AGenerator::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (m_bPlaying)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_fTimer = fmodf(m_fTimer, 0.5f) + 0.5f;
		}
	}
}

void AGenerator::FillSound()
{
	AudioComponent->SetSound(LoopSound.Sound);
	AudioComponent->Play();
	m_bPlaying = true;
	m_fTimer = FMath::FRand() * 0.5f;
}

void AGenerator::EmptySound()
{
	AudioComponent->Stop();
	m_bPlaying = false;
}
