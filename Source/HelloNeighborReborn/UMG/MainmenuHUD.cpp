#include "HelloNeighborReborn.h"
#include "UMG/MainmenuHUD.h"
#include "Framework/GestMgr.h"
#include "Framework/GuiElements.h"
#include "Camera/CameraActor.h"

AMainmenuHUD::AMainmenuHUD()
	: m_pPanel(NULL)
{
}

void AMainmenuHUD::BeginDestroy()
{
	Super::BeginDestroy();

	if (m_pPanel)
	{
		delete m_pPanel;
	}
}

void AMainmenuHUD::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->SpawnActor<AGestMgr>(AGestMgr::StaticClass());
	GetWorld()->GetFirstPlayerController()->bShowMouseCursor = true;
	for (TActorIterator<ACameraActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(FName(TEXT("MenuCamera"))))
		{
			GetWorld()->GetFirstPlayerController()->SetViewTarget(*It);
			break;
		}
	}
	m_pPanel = new FGuiPanel(GetWorld());
	m_pPanel->AddWindow(new FGuiWindowMain(NormalFont, SmallFont, false));
}

void AMainmenuHUD::DrawHUD()
{
	Super::DrawHUD();

	m_pPanel->Draw(this);
}

void AMainmenuHUD::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	m_pPanel->Tick(DeltaSeconds);
}
