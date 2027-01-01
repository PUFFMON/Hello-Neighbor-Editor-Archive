// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Banana.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ABanana::ABanana()
{
	TimeSlipping = 2.0f;
	m_eCurrentMesh = FULL_BANANA;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &ABanana::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &ABanana::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
}

void ABanana::BeginPlay()
{
	Super::BeginPlay();
	SetBananaMesh(FULL_BANANA);
	pHuman = AHuman::FindHuman();
	pSosed = ASosed::FindSosed();
}

void ABanana::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// Not the mesh: BP_Banana uses the same one for the whole banana and the peel.
	if (m_eCurrentMesh == PEEL_BANANA)
	{
		if (pHuman && pHuman->IsRun())
		{
			pHuman->SetSlippingToBanana(TimeSlipping, this);
		}
	}
}

#if WITH_EDITOR
void ABanana::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	Super::PostEditChangeProperty(e);
}
#endif

void ABanana::SetBananaMesh(EBananaMesh eMesh)
{
	if (eMesh == FULL_BANANA)
	{
		StaticMeshComponent->SetStaticMesh(MeshFullBanana);
	}
	else if (eMesh == PEEL_BANANA)
	{
		StaticMeshComponent->SetStaticMesh(MeshPellBanana);
	}
	m_eCurrentMesh = eMesh;
}

void ABanana::OnInteractChange(AActor* pInteractMaker)
{
	OnChangeMode(FlatComponent->Mode, FlatComponent->Mode);
}

void ABanana::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (InteractiveComponent->bInteract && (newMode == EFlatMode::FM_HumanHand || newMode == EFlatMode::FM_SosedHand))
	{
		SetBananaMesh(PEEL_BANANA);
	}
}
