// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "HUD/GameplayHUD.h"
#include "HUD/HudWidgets.h"

AGameplayHUD::AGameplayHUD(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Cross = new FHudImage();
	InventoryPage = new FHudInventoryPage();
	Pictures = new FHudWidget();
}

void AGameplayHUD::BeginPlay()
{
	Super::BeginPlay();
	Cross->SetTexture(CrossTexture);
}

void AGameplayHUD::BeginDestroy()
{
	Super::BeginDestroy();
	delete Cross;
	Cross = nullptr;
	delete InventoryPage;
	InventoryPage = nullptr;
	delete Pictures;
	Pictures = nullptr;
}

void AGameplayHUD::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Cross->CenterOnScreen();
	InventoryPage->TickAll(DeltaSeconds);
	Pictures->TickAll(DeltaSeconds);
}

void AGameplayHUD::DrawHUD()
{
	Super::DrawHUD();
	Pictures->DrawAll(this);
	InventoryPage->DrawAll(this);
	Cross->DrawAll(this);
}
