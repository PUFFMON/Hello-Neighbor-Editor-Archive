// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Binoculars.h"
#include "Framework/Util.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "UMG/Cursor.h"

ABinoculars::ABinoculars()
{
	m_fDefaultFOV = 90.0f;
	m_eState = NOT_ZOOMING;
	m_pHuman = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &ABinoculars::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &ABinoculars::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnChangeModeDelegate.AddUObject(this, &ABinoculars::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABinoculars::BeginPlay()
{
	Super::BeginPlay();
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRefreshDelegate.AddUObject(this, &ABinoculars::RefreshGameData);
	}
}

void ABinoculars::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!m_pHuman)
	{
		m_pHuman = AHuman::FindHuman();
		if (m_pHuman)
		{
			m_fDefaultFOV = m_pHuman->GetPlayerController()->PlayerCameraManager->GetFOVAngle();
		}
	}
}

void ABinoculars::OnInteractChange(AActor* pInteractMaker)
{
	if (m_eState == NOT_ZOOMING)
	{
		Zooming();
		m_eState = ZOOMING;
		m_pHuman->GetPlayerController()->PlayerCameraManager->SetFOV(BinocularsFOV);
		UCursor::GetInstance()->Hide();
	}
	else if (m_eState == ZOOMING)
	{
		NotZooming();
		m_eState = NOT_ZOOMING;
		m_pHuman->GetPlayerController()->PlayerCameraManager->SetFOV(m_fDefaultFOV);
		UCursor::GetInstance()->Show();
	}
}

void ABinoculars::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (oldMode == EFlatMode::FM_HumanHand && m_eState == ZOOMING)
	{
		NotZooming();
		m_eState = NOT_ZOOMING;
		m_pHuman->GetPlayerController()->PlayerCameraManager->SetFOV(m_fDefaultFOV);
		UCursor::GetInstance()->Show();
	}
}

void ABinoculars::RefreshGameData()
{
	if (IsActorInitialized() && m_eState == ZOOMING)
	{
		NotZooming();
		m_eState = NOT_ZOOMING;
		m_pHuman->GetPlayerController()->PlayerCameraManager->SetFOV(m_fDefaultFOV);
		UCursor::GetInstance()->Show();
	}
	m_pHuman = nullptr;
}

#if WITH_EDITOR
void ABinoculars::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	Super::PostEditChangeProperty(e);
}
#endif
