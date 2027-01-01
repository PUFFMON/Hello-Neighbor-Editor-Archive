#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Crow.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ACrow::ACrow()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ACrow::BeginPlay()
{
	Super::BeginPlay();
	m_pHuman = AHuman::FindHuman();
	m_fTimer = FMath::FRand() * 0.5f;
}

void ACrow::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_pHuman)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.5f)
		{
			m_fTimer = fmodf(m_fTimer, 0.5f) + 0.5f;
			if (m_pHuman->IsPlayerSee(GetActorLocation(), this))
			{
				UFlatStatics::PlaySound(GetWorld(), SeeSound, this, true, GetCenter(), true, m_pHuman->GetActorLocation());
				m_fTimer = 3.0f;
			}
		}
	}
}