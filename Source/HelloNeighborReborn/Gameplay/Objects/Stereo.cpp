#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stereo.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Sosed.h"

AStereo::AStereo()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AStereo::OnAction);
	FlatComponent->Type = EFlatType::FT_Physic;
	Radius = 500.0f;
}

void AStereo::BeginPlay()
{
	m_bPlaying = false;
	AFlatActor::BeginPlay();
}

void AStereo::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (m_bPlaying)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_fTimer += 0.5f;
			PlaySound(Sound, false, !m_bBySosed, GetCenter());
		}
	}
}

void AStereo::FillSound()
{
	m_bPlaying = true;
	AudioComponent->SetSound(Sound.Sound);
	AudioComponent->Play();
	m_fTimer = FMath::FRand() * 0.5f;
}

void AStereo::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	m_bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
	ElectricComponent->m_bEnabled = !ElectricComponent->m_bEnabled;
}