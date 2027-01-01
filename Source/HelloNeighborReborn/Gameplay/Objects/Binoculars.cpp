#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Binoculars.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "UMG/Cursor.h"

// (blank lines keep the check() calls on the original's line numbers)

ABinoculars::ABinoculars()
{
	m_fDefaultFOV = 90.0f;
	m_nState = 0;
	m_pHuman = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ABinoculars::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ABinoculars::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnModeChanged.AddUObject(this, &ABinoculars::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABinoculars::BeginPlay()
{
	Super::BeginPlay();
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRestoreLevel.AddUObject(this, &ABinoculars::RefreshGameData);
	}
}

void ABinoculars::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_pHuman)
	{
		return;
	}
	m_pHuman = AHuman::FindHuman();
	if (m_pHuman)
	{
		m_fDefaultFOV = Cast<APlayerController>(m_pHuman->Controller)->PlayerCameraManager->GetFOVAngle();
	}
}









void ABinoculars::OnInteractChanged(AActor* pActor)
{
	if (m_nState == 0)
	{
		Zooming();
		m_nState = 1;
		Cast<APlayerController>(m_pHuman->Controller)->PlayerCameraManager->SetFOV(BinocularsFOV);
		UCursor* pCursor = UCursor::GetInstance();
		check(pCursor);
		pCursor->Hide();
		return;
	}

	// zooming: back to the normal view
	// and the cursor
	if (m_nState == 1)
	{
		NotZooming();
		m_nState = 0;
		Cast<APlayerController>(m_pHuman->Controller)->PlayerCameraManager->SetFOV(m_fDefaultFOV);
		UCursor* pCursor = UCursor::GetInstance();
		check(pCursor);
		pCursor->Show();
	}
}









void ABinoculars::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (OldMode == EFlatMode::FM_HumanHand && m_nState == 1)
	{
		NotZooming();
		m_nState = 0;
		Cast<APlayerController>(m_pHuman->Controller)->PlayerCameraManager->SetFOV(m_fDefaultFOV);
		UCursor* pCursor = UCursor::GetInstance();
		check(pCursor);
		pCursor->Show();
	}
}







void ABinoculars::RefreshGameData()
{
	if (!IsActorInitialized() || m_nState != 1)
	{
		m_pHuman = nullptr;
		return;
	}
	NotZooming();
	m_nState = 0;
	Cast<APlayerController>(m_pHuman->Controller)->PlayerCameraManager->SetFOV(m_fDefaultFOV);
	UCursor* pCursor = UCursor::GetInstance();
	check(pCursor);
	pCursor->Show();
	m_pHuman = nullptr;
}
