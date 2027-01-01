#include "HelloNeighborReborn.h"
#include "UMG/GameplayHUD.h"
#include "Framework/GuiElements.h"
#include "Gameplay/Human/Human.h"

AGameplayHUD::AGameplayHUD(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	m_pInventory = new FGuiInventory();
	m_pRoot = new FGuiNode();
	m_pMap = new FGuiMap();
}

void AGameplayHUD::BeginDestroy()
{
	Super::BeginDestroy();

	if (m_pInventory)
	{
		delete m_pInventory;
	}
	if (m_pRoot)
	{
		delete m_pRoot;
	}
	if (m_pMap)
	{
		delete m_pMap;
	}
}

void AGameplayHUD::BeginPlay()
{
	Super::BeginPlay();
}

void AGameplayHUD::DrawHUD()
{
	Super::DrawHUD();

	m_pRoot->Draw(this);
	m_pInventory->Draw(this);
}

void AGameplayHUD::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	m_pInventory->Tick(DeltaSeconds);
	m_pRoot->Tick(DeltaSeconds);
	m_pMap->Tick(DeltaSeconds);
}

FGuiNode* AGameplayHUD::GetRoot()
{
	return m_pRoot;
}
