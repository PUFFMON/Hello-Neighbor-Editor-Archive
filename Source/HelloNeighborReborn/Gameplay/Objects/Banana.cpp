#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Banana.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ABanana::ABanana()
{
	TimeSlipping = 2.0f;
	m_nState = 0;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ABanana::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ABanana::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
}

void ABanana::BeginPlay()
{
	Super::BeginPlay();
	StaticMeshComponent->SetStaticMesh(MeshFullBanana);
	m_nState = 0;
	m_pHuman = AHuman::FindHuman();
	m_pSosed = ASosed::FindSosed();
}

void ABanana::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 1 && m_pHuman && m_pHuman->m_bRun)
	{
		m_pHuman->SetSlipping(TimeSlipping, this);
	}
}

void ABanana::OnInteractChanged(AActor* pActor)
{
	if (InteractiveComponent->bInteract && (FlatComponent->Mode == EFlatMode::FM_HumanHand || FlatComponent->Mode == EFlatMode::FM_SosedHand))
	{
		StaticMeshComponent->SetStaticMesh(MeshPellBanana);
		m_nState = 1;
	}
}