// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "HUD/MainmenuHUD.h"
#include "Framework/GestMgr.h"
#include "HUD/HudWidgets.h"

AMainmenuHUD::AMainmenuHUD()
{
}

void AMainmenuHUD::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->SpawnActor<AGestMgr>();
	if (PlayerOwner)
	{
		PlayerOwner->bShowMouseCursor = true;
	}
	Pages = new FHudPages(GetWorld());
	Pages->Add(new FHudMenuPage(NormalFont, SmallFont, false));
}

void AMainmenuHUD::BeginDestroy()
{
	Super::BeginDestroy();
	delete Pages;
	Pages = nullptr;
}

void AMainmenuHUD::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Pages)
	{
		Pages->Tick(DeltaSeconds);
	}
}

void AMainmenuHUD::DrawHUD()
{
	Super::DrawHUD();
	if (Pages)
	{
		Pages->Draw(this);
	}
}
