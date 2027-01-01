#include "HelloNeighborReborn.h"
#include "Framework/GuiElements.h"
#include "GameFramework/GameUserSettings.h"
#include "Scalability.h"
#include "DynamicRHI.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Framework/GestMgr.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Sosed.h"

FGuiRect::FGuiRect()
{
}

void FGuiRect::OnDraw(AHUD* HUD)
{
	const FLinearColor DrawColor(Color.R, Color.G, Color.B, fOpacity);
	const float Y = GetAbsoluteY() + GetLocalMinY();
	const float X = GetAbsoluteX() + GetLocalMinX();
	HUD->DrawRect(DrawColor, X, Y, GetLocalSizeX(), GetLocalSizeY());
}

FGuiText::FGuiText()
	: pFont(NULL)
{
}

// AHUD::DrawText centers the text on the screen center plus the position
void FGuiText::OnDraw(AHUD* HUD)
{
	FLinearColor DrawColor = Color;
	DrawColor.A = pParent ? pParent->fOpacity * fOpacity : fOpacity;
	const FLinearColor TextColor = DrawColor.ToFColor(true);
	HUD->DrawText(strText, TextColor, GetAbsoluteX() - UFlatStatics::ScreenSizeX() * 0.5f, GetAbsoluteY() - UFlatStatics::ScreenSizeY() * 0.5f, pFont, 1.0f, false);
}

FVector2D FGuiText::OnGetMin() const
{
	if (strText.GetCharArray().Num() > 0)
	{
		const FVector2D vTextSize = CalcStringSize();
		return FVector2D(-vTextSize.X * 0.5f, -vTextSize.Y * 0.5f);
	}
	return FVector2D::ZeroVector;
}

FVector2D FGuiText::OnGetMax() const
{
	if (strText.GetCharArray().Num() > 0)
	{
		const FVector2D vTextSize = CalcStringSize();
		return FVector2D(vTextSize.X * 0.5f, vTextSize.Y * 0.5f);
	}
	return FVector2D::ZeroVector;
}

FVector2D FGuiText::CalcStringSize() const
{
	TArray<FString> Lines;
	strText.ParseIntoArray(Lines, TEXT("\n"), false);
	float fCharWidth;
	float fCharHeight;
	pFont->GetCharSize(TEXT('H'), fCharWidth, fCharHeight);
	FVector2D vResult = FVector2D::ZeroVector;
	for (int32 i = 0; i < Lines.Num(); i++)
	{
		int32 nHeight;
		int32 nWidth;
		pFont->GetStringHeightAndWidth(Lines[i], nHeight, nWidth);
		if (vResult.X <= (float)nWidth)
		{
			vResult.X = (float)nWidth;
		}
		vResult.Y = (float)(Lines.Num() - 1) * fCharHeight * 0.5f + (float)Lines.Num() * fCharHeight;
	}
	return vResult;
}

FGuiTexture::FGuiTexture()
	: pTexture(NULL)
	, vSize(FVector2D::ZeroVector)
	, vOffset(FVector2D::ZeroVector)
{
}

void FGuiTexture::OnDraw(AHUD* HUD)
{
	if (!pTexture)
	{
		return;
	}
	const float fWorldScaleY = pParent ? pParent->vScale.Y * vScale.Y : vScale.Y;
	const float fWorldScaleX = pParent ? pParent->vScale.X * vScale.X : vScale.X;
	const FLinearColor Tint(1.0f, 1.0f, 1.0f, pParent ? pParent->fOpacity * fOpacity : fOpacity);
	const FVector2D vPivot(GetLocalCenterX() / GetLocalSizeX(), GetLocalCenterY() / GetLocalSizeY());
	const float fWorldYaw = GetAbsoluteYaw();
	const float fWorldY = GetAbsoluteY();
	const float fWorldX = GetAbsoluteX();
	HUD->DrawTexture(pTexture,
		(int32)(fWorldScaleX * vOffset.X + fWorldX),
		(int32)(fWorldScaleY * vOffset.Y + fWorldY),
		(int32)((OnGetMax().X - OnGetMin().X) * fWorldScaleX),
		(int32)((OnGetMax().Y - OnGetMin().Y) * fWorldScaleY),
		vOffset.X / pTexture->GetSurfaceWidth(),
		vOffset.Y / pTexture->GetSurfaceHeight(),
		(vSize.X + vOffset.X) / pTexture->GetSurfaceWidth(),
		(vSize.Y + vOffset.Y) / pTexture->GetSurfaceHeight(),
		Tint, BLEND_Translucent, 1.0f, false, fWorldYaw, vPivot);
}

FVector2D FGuiTexture::OnGetMin() const
{
	return vOffset;
}

FVector2D FGuiTexture::OnGetMax() const
{
	return FVector2D(vSize.X + vOffset.X, vSize.Y + vOffset.Y);
}

void FGuiTexture::SetTexture(UTexture* Texture)
{
	if (Texture)
	{
		const float fHeight = Texture->GetSurfaceHeight();
		const float fWidth = Texture->GetSurfaceWidth();
		pTexture = Texture;
		vSize = FVector2D(fWidth, fHeight);
		return;
	}
	vSize = FVector2D::ZeroVector;
	pTexture = NULL;
}

FGuiButton::FGuiButton()
{
	pImage = new FGuiTexture();
	Add(pImage);
	pText = new FGuiText();
	pText->vPosition = pImage->GetCenter() - pText->GetCenter();
	pText->Color = FColor(67, 93, 72);
	pImage->Add(pText);
	pNormalTexture = NULL;
	pPressedTexture = NULL;
	NormalColor = FColor(128, 128, 128);
	PressedColor = FColor(96, 96, 96);
	nState = 0;
}

void FGuiButton::OnDraw(AHUD* HUD)
{
	if (!pNormalTexture || !pPressedTexture)
	{
		const FVector2D vMin = pText->GetAbsolute() + pText->GetMin();
		FLinearColor DrawColor = nState == 1 ? PressedColor : NormalColor;
		DrawColor.A = pParent ? pParent->fOpacity * fOpacity : fOpacity;
		const FVector2D vRect = pText->GetSize();
		HUD->DrawRect(DrawColor, vMin.X, vMin.Y, vRect.X, vRect.Y);
	}
}

// The left mouse button's events of this tick (AGestMgr): pressed over the button: pressed (the events used up);
// pressed: released over it: clicked, released elsewhere or held outside: normal again (the events used up); clicked:
// normal again
void FGuiButton::OnTick(float DeltaTime)
{
	if (nState == 0)
	{
		AGestMgr* pGestMgr = AGestMgr::FindGestMgr();
		if (pGestMgr->m_States[0].Events[0] && IsCursorOver(pGestMgr->m_States[0].Events[0]->Position))
		{
			pGestMgr->Empty();
			nState = 1;
		}
	}
	else if (nState == 1)
	{
		AGestMgr* pGestMgr = AGestMgr::FindGestMgr();
		if (pGestMgr->m_States[0].Events[1])
		{
			nState = IsCursorOver(pGestMgr->m_States[0].Events[1]->Position) ? 2 : 0;
		}
		else if (!pGestMgr->m_States[0].Events[2] || !IsCursorOver(pGestMgr->m_States[0].Events[2]->Position))
		{
			nState = 0;
		}
		pGestMgr->Empty();
	}
	else if (nState == 2)
	{
		nState = 0;
	}
}

void FGuiButton::SetTextures(UTexture* NormalTexture, UTexture* PressedTexture, const FVector2D& Size)
{
	pNormalTexture = NormalTexture;
	pPressedTexture = PressedTexture;
	vSize = Size;
	pImage->vSize = Size;
	pImage->pTexture = NormalTexture;
	pImage->Remove(pText);
	pText->vPosition = pImage->GetCenter() - pText->GetCenter();
	pImage->Add(pText);
}

FGuiInventory::FGuiInventory()
	: pInventoryComponent(NULL)
{
	pBackground = new FGuiTexture();
	Add(pBackground);
	UObject* pTexture = StaticLoadObject(UTexture2D::StaticClass(), NULL, TEXT("Texture'/Game/gui/inventory.inventory'"));
	pBackground->SetTexture(Cast<UTexture>(pTexture));
	for (int32 i = 0; i < 4; i++)
	{
		pSlots[i] = new FGuiNode();
		switch (i)
		{
		case 0:
			// top
			pSlots[0]->vPosition.X = pBackground->GetMinX() * 0.5f + pBackground->GetMaxX() * 0.5f;
			pSlots[0]->vPosition.Y = pBackground->GetMinY() + 40.0f;
			break;
		case 1:
			// left
			pSlots[1]->vPosition.Y = pBackground->GetMinY() * 0.5f + pBackground->GetMaxY() * 0.5f;
			pSlots[1]->vPosition.X = pBackground->GetMinX() + 40.0f;
			break;
		case 2:
			// right
			pSlots[2]->vPosition.Y = pBackground->GetMinY() * 0.5f + pBackground->GetMaxY() * 0.5f;
			pSlots[2]->vPosition.X = pBackground->GetMaxX() - 40.0f;
			break;
		default:
			// bottom
			pSlots[i]->vPosition.X = pBackground->GetMinX() * 0.5f + pBackground->GetMaxX() * 0.5f;
			pSlots[i]->vPosition.Y = pBackground->GetMaxY() - 40.0f;
			break;
		}
		pBackground->Add(pSlots[i]);
	}
	for (int32 i = 0; i < 4; i++)
	{
		pIcons[i] = new FGuiTexture();
		pSlots[i]->Add(pIcons[i]);
	}
	nSelectedSlot = -1;
	nSelectState = 0;
	pInventoryComponent = NULL;
}

FGuiInventory::~FGuiInventory()
{
}

void FGuiInventory::OnTick(float DeltaTime)
{
	if (!pInventoryComponent)
	{
		if (AHuman* pHuman = AHuman::FindHuman())
		{
			pInventoryComponent = pHuman->InventoryComponent;
		}
		return;
	}
	if (nSelectState == 1)
	{
		FGuiNode* pSlot = pSlots[nSelectedSlot];
		if (DeltaTime * 2.0f < FMath::Abs(1.2f - pSlot->vScale.X))
		{
			pSlot->vScale.X += DeltaTime * 2.0f;
			pSlots[nSelectedSlot]->vScale.Y = pSlots[nSelectedSlot]->vScale.X;
		}
		else
		{
			pSlot->vScale.X = 1.2f;
			pSlot->vScale.Y = 1.2f;
			nSelectState = 2;
		}
	}
	// the icons follow the inventory when it changed
	if (Items.Num() == pInventoryComponent->items.Num())
	{
		bool bChanged = false;
		for (int32 i = 0; i < Items.Num(); i++)
		{
			if (Items[i] != pInventoryComponent->items[i])
			{
				bChanged = true;
				break;
			}
		}
		if (!bChanged)
		{
			return;
		}
	}
	Items.SetNum(FMath::Min(pInventoryComponent->items.Num(), 4));
	for (int32 i = 0; i < Items.Num(); i++)
	{
		Items[i] = pInventoryComponent->items[i];
		if (!pInventoryComponent->items[i])
		{
			pIcons[i]->SetTexture(NULL);
		}
		else
		{
			pIcons[i]->SetTexture(pInventoryComponent->items[i]->FlatComponent->ItemIcon);
			// the icon is centered on its slot
			pIcons[i]->vPosition = -pIcons[i]->GetCenter();
		}
	}
}

FGuiMap::FGuiMap()
{
	pFloor1 = new FGuiTexture();
	Add(pFloor1);
	UObject* pTexture = StaticLoadObject(UTexture2D::StaticClass(), NULL, TEXT("Texture'/Game/gui/floor_1.floor_1'"));
	pFloor1->SetTexture(Cast<UTexture>(pTexture));
	pFloor1->FixBounds();
	pFloor1->SetScale(0.3f);
	pFloor1->vPosition = FVector2D(-(pFloor1->GetMinX() * pFloor1->vScale.X), -(pFloor1->GetMinY() * pFloor1->vScale.Y));
	pFloor2 = new FGuiTexture();
	Add(pFloor2);
	pTexture = StaticLoadObject(UTexture2D::StaticClass(), NULL, TEXT("Texture'/Game/gui/floor_2.floor_2'"));
	pFloor2->SetTexture(Cast<UTexture>(pTexture));
	pFloor2->FixBounds();
	pFloor2->SetScale(0.3f);
	// placed by the first floor's bounds
	pFloor2->vPosition = FVector2D(-(pFloor1->GetMinX() * pFloor2->vScale.X), -(pFloor1->GetMinY() * pFloor2->vScale.Y));
	pFloor2->bVisible = false;
	pHuman = NULL;
	pSosed = NULL;
	pHumanDot = new FGuiRect();
	pHumanDot->bFixedBounds = true;
	pHumanDot->vFixedMin = FVector2D(-5.0f, -5.0f);
	pHumanDot->vFixedMax = FVector2D(5.0f, 5.0f);
	pFloor1->Add(pHumanDot);
	pHumanDot->Color = FColor(0, 255, 0);
	pSosedDot = new FGuiRect();
	pSosedDot->bFixedBounds = true;
	pSosedDot->vFixedMin = FVector2D(-5.0f, -5.0f);
	pSosedDot->vFixedMax = FVector2D(5.0f, 5.0f);
	pFloor1->Add(pSosedDot);
	pSosedDot->Color = FColor(255, 0, 0);
}

FGuiMap::~FGuiMap()
{
}

// The house is 2948 wide on the floor maps, its corner at (2416, 4088)
void FGuiMap::OnTick(float DeltaTime)
{
	if (!pHuman)
	{
		pHuman = AHuman::FindHuman();
	}
	if (!pSosed)
	{
		pSosed = ASosed::FindSosed();
	}
	const float fScale = pFloor1->GetLocalSizeX() / 2948.0f;
	if (pHuman)
	{
		pHumanDot->vPosition = FVector2D((2416.0f - pHuman->GetActorLocation().X) * fScale, (4088.0f - pHuman->GetActorLocation().Y) * fScale);
		pHumanDot->bVisible = pHumanDot->vPosition.X >= pFloor1->GetLocalMinX() && pHumanDot->vPosition.X < pFloor1->GetLocalMaxX() && pHumanDot->vPosition.Y >= pFloor1->GetLocalMinY() && pHumanDot->vPosition.Y < pFloor1->GetLocalMaxY();
		if (pHuman->GetActorLocation().Z <= 300.0f)
		{
			if (pFloor2->Children.Find(pHumanDot) >= 0)
			{
				pFloor2->Remove(pHumanDot);
				pFloor1->Add(pHumanDot);
				pFloor1->bVisible = true;
				pFloor2->bVisible = false;
			}
		}
		else if (pFloor1->Children.Find(pHumanDot) >= 0)
		{
			pFloor1->Remove(pHumanDot);
			pFloor2->Add(pHumanDot);
			pFloor1->bVisible = false;
			pFloor2->bVisible = true;
		}
	}
	if (pSosed)
	{
		pSosedDot->vPosition = FVector2D((2416.0f - pSosed->GetActorLocation().X) * fScale, (4088.0f - pSosed->GetActorLocation().Y) * fScale);
		if (pSosed->GetActorLocation().Z <= 300.0f)
		{
			if (pFloor2->Children.Find(pSosedDot) >= 0)
			{
				pFloor2->Remove(pSosedDot);
				pFloor1->Add(pSosedDot);
			}
		}
		else if (pFloor1->Children.Find(pSosedDot) >= 0)
		{
			pFloor1->Remove(pSosedDot);
			pFloor2->Add(pSosedDot);
		}
	}
}

FGuiWindow::FGuiWindow(UObject* Owner, bool Modal)
	: pOwner(Owner)
	, pPanel(NULL)
	, nState(0)
	, bModal(Modal)
	, bOpaque(true)
{
}

FGuiWindow::FGuiWindow(bool Modal)
	: pOwner(NULL)
	, pPanel(NULL)
	, nState(0)
	, bModal(Modal)
	, bOpaque(true)
{
}

void FGuiWindow::OnDraw(AHUD* HUD)
{
}

void FGuiWindow::OnTick(float DeltaTime)
{
}

// 700 x 500 in the middle of the screen, more opaque as the pause menu; the buttons one under the other with the same
// space between them
FGuiWindowMain::FGuiWindowMain(UFont* NormalFont, UFont* SmallFont, bool Pause)
	: FGuiWindow(false)
	, bPause(Pause)
	, pNormalFont(NormalFont)
	, pSmallFont(SmallFont)
{
	bFixedBounds = true;
	vFixedMin = FVector2D::ZeroVector;
	vFixedMax = FVector2D(700.0f, 500.0f);
	vPosition = UFlatStatics::ScreenCenter() - GetCenter();
	fOpacity = bPause ? 200.0f / 255.0f : 128.0f / 255.0f;
	pNewGame = NULL;
	pLoad = NULL;
	pResume = NULL;
	pExit = NULL;
	const bool bSave = FPlatformFileManager::Get().GetPlatformFile().FileExists(*(FPaths::GameSavedDir() + TEXT("save.dat")));
	Buttons.SetNum((bPause ? 1 : 0) + 3 + (bSave ? 1 : 0));
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i] = new FGuiButton();
		Buttons[i]->pText->pFont = pNormalFont;
		Buttons[i]->PressedColor = FColor(96, 96, 96);
		Buttons[i]->NormalColor = FColor(128, 128, 128);
		Buttons[i]->pText->Color = FColor::White;
		Buttons[i]->fOpacity = 0.5f;
	}
	int32 nButton = 0;
	if (bPause)
	{
		Buttons[0]->pText->SetText(TEXT("Resume"));
		pResume = Buttons[0];
		nButton = 1;
	}
	Buttons[nButton]->pText->SetText(TEXT("New Game"));
	pNewGame = Buttons[nButton];
	nButton++;
	if (bSave)
	{
		Buttons[nButton]->pText->SetText(TEXT("Load"));
		pLoad = Buttons[nButton];
		nButton++;
	}
	Buttons[nButton]->pText->SetText(TEXT("Settings"));
	pSettings = Buttons[nButton];
	nButton++;
	Buttons[nButton]->pText->SetText(TEXT("Exit"));
	pExit = Buttons[nButton];
	float fHeight = 0.0f;
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		fHeight += Buttons[i]->GetSizeY();
	}
	const float fSpace = (GetSizeY() - fHeight) / (float)(Buttons.Num() + 1);
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i]->vPosition.X = GetCenterX() - Buttons[i]->GetCenterX();
		if (i == 0)
		{
			Buttons[i]->vPosition.Y = GetMinY() + fSpace - Buttons[i]->GetMinY();
		}
		else
		{
			Buttons[i]->vPosition.Y = Buttons[i - 1]->GetGlobalMaxY() + fSpace - Buttons[i]->GetMinY();
		}
		Add(Buttons[i]);
	}
	nAction = 0;
}

FGuiWindowMain::~FGuiWindowMain()
{
}

void FGuiWindowMain::OnDraw(AHUD* HUD)
{
	const uint8 nColor = bPause ? 0 : 16;
	const FLinearColor DrawColor = FColor(nColor, nColor, nColor, (uint8)(fOpacity * 255.0f));
	const FVector2D vRect = GetSize();
	const FVector2D vMin = GetMin() + GetAbsolute();
	HUD->DrawRect(DrawColor, vMin.X, vMin.Y, vRect.X, vRect.Y);
}

// A clicked button: New Game / Load hide the window, the level opens the next tick (a new game deletes the saved game
// first); Exit quits; Settings opens the settings window on top; Resume closes the window
void FGuiWindowMain::OnTick(float DeltaTime)
{
	if (nAction == 1)
	{
		if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*(FPaths::GameSavedDir() + TEXT("save.dat"))))
		{
			FPlatformFileManager::Get().GetPlatformFile().DeleteFile(*(FPaths::GameSavedDir() + TEXT("save.dat")));
		}
		UGameplayStatics::OpenLevel(pPanel->pWorld, TEXT("Gameplay"));
	}
	else if (nAction == 2)
	{
		UGameplayStatics::OpenLevel(pPanel->pWorld, TEXT("Gameplay"));
		AHelloNeighborRebornGameMode::LoadGameName(FPaths::GameSavedDir() + TEXT("save.dat"));
	}
	if (pNewGame && pNewGame->nState == 2)
	{
		bVisible = false;
		nAction = 1;
		return;
	}
	if (pLoad && pLoad->nState == 2)
	{
		bVisible = false;
		nAction = 2;
		return;
	}
	if (pExit && pExit->nState == 2)
	{
		pPanel->pWorld->GetFirstPlayerController()->ConsoleCommand("quit");
	}
	else if (pSettings && pSettings->nState == 2)
	{
		pPanel->AddWindow(new FGuiWindowSettings(pNormalFont, pSmallFont, bPause));
	}
	else if (pResume && pResume->nState == 2)
	{
		nState = 1;
	}
}

// Like the main window: the note at the top, the buttons (quality, resolution, fullscreen, back) under it
FGuiWindowSettings::FGuiWindowSettings(UFont* NormalFont, UFont* SmallFont, bool Pause)
	: FGuiWindow(false)
	, bPause(Pause)
{
	bFixedBounds = true;
	vFixedMin = FVector2D::ZeroVector;
	vFixedMax = FVector2D(700.0f, 500.0f);
	vPosition = UFlatStatics::ScreenCenter() - GetCenter();
	fOpacity = bPause ? 200.0f / 255.0f : 128.0f / 255.0f;
	pNote = new FGuiText();
	pNote->pFont = SmallFont;
	pNote->SetText(TEXT("Screen settings will apply after restart"));
	pNote->vPosition.X = GetCenterX() - pNote->GetCenterX();
	pNote->vPosition.Y = GetMinY() + 5.0f - pNote->GetMinY();
	Add(pNote);
	Buttons.SetNum(4);
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i] = new FGuiButton();
		Buttons[i]->pText->pFont = NormalFont;
		Buttons[i]->PressedColor = FColor(96, 96, 96);
		Buttons[i]->NormalColor = FColor(128, 128, 128);
		Buttons[i]->pText->Color = FColor::White;
		Buttons[i]->fOpacity = 0.5f;
	}
	pQuality = Buttons[0];
	pResolution = Buttons[1];
	pFullscreen = Buttons[2];
	Buttons[3]->pText->SetText(TEXT("Back"));
	pBack = Buttons[3];
	UpdateButtons();
	float fHeight = 0.0f;
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		fHeight += Buttons[i]->GetSizeY();
	}
	const float fSpace = (GetMaxY() - pNote->GetGlobalMaxY() - fHeight) / (float)(Buttons.Num() + 1);
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i]->vPosition.X = GetCenterX() - Buttons[i]->GetCenterX();
		if (i == 0)
		{
			Buttons[i]->vPosition.Y = pNote->GetGlobalMaxY() + fSpace - Buttons[i]->GetMinY();
		}
		else
		{
			Buttons[i]->vPosition.Y = Buttons[i - 1]->GetGlobalMaxY() + fSpace - Buttons[i]->GetMinY();
		}
		Add(Buttons[i]);
	}
}

FGuiWindowSettings::~FGuiWindowSettings()
{
}

void FGuiWindowSettings::OnDraw(AHUD* HUD)
{
	const uint8 nColor = bPause ? 0 : 16;
	const FLinearColor DrawColor = FColor(nColor, nColor, nColor, (uint8)(fOpacity * 255.0f));
	const FVector2D vRect = GetSize();
	const FVector2D vMin = GetMin() + GetAbsolute();
	HUD->DrawRect(DrawColor, vMin.X, vMin.Y, vRect.X, vRect.Y);
}

// A clicked button:
//   Resolution: the next resolution of the display (at least 800 x 600) above the current one, else the smallest one
//   Fullscreen: on or off
//   Quality: the next single quality level (low, medium, high, epic, low...)
//   Back: the quality levels saved and applied, the settings saved; the window closed
void FGuiWindowSettings::OnTick(float DeltaTime)
{
	if (pResolution->nState == 2)
	{
		const FIntPoint Current = GEngine->GetGameUserSettings()->GetScreenResolution();
		FScreenResolutionArray Resolutions;
		RHIGetAvailableResolutions(Resolutions, false);
		FIntPoint Best(-1, -1);
		int32 nBestDiff = 0;
		for (int32 i = 0; i < Resolutions.Num(); i++)
		{
			const FIntPoint Resolution(Resolutions[i].Width, Resolutions[i].Height);
			if (Resolution.X >= Current.X && Resolution.Y >= Current.Y && Resolution.X >= 800 && Resolution.Y >= 600)
			{
				const int32 nDiff = (Resolution.X - Current.X) * 10000 - Current.Y + Resolution.Y;
				if ((Best.X <= 0 && nDiff > 0 && (Resolution.X != Current.X || Resolution.Y != Current.Y)) || nDiff < nBestDiff)
				{
					Best = Resolution;
					nBestDiff = nDiff;
				}
			}
		}
		if (Best.X <= 0)
		{
			for (int32 i = 0; i < Resolutions.Num(); i++)
			{
				const FIntPoint Resolution(Resolutions[i].Width, Resolutions[i].Height);
				if (Resolution.X >= 800 && Resolution.Y >= 600 && (Best.X <= 0 || Resolution.X < Best.X || (Resolution.X == Best.X && Resolution.Y < Best.Y)))
				{
					Best = Resolution;
				}
			}
		}
		GEngine->GetGameUserSettings()->SetScreenResolution(Best);
		UpdateButtons();
	}
	else if (pFullscreen->nState == 2)
	{
		GEngine->GetGameUserSettings()->SetFullscreenMode(GEngine->GetGameUserSettings()->GetFullscreenMode() == EWindowMode::Fullscreen ? EWindowMode::Windowed : EWindowMode::Fullscreen);
		UpdateButtons();
	}
	else if (pQuality->nState == 2)
	{
		int32 nQuality = GEngine->GetGameUserSettings()->ScalabilityQuality.TextureQuality + 1;
		if (nQuality > 3)
		{
			nQuality = 0;
		}
		GEngine->GetGameUserSettings()->ScalabilityQuality.SetFromSingleQualityLevel(nQuality);
		UpdateButtons();
	}
	else if (pBack->nState == 2)
	{
		Scalability::SaveState(GGameUserSettingsIni);
		Scalability::SetQualityLevels(GEngine->GetGameUserSettings()->ScalabilityQuality);
		GEngine->GetGameUserSettings()->SaveSettings();
		nState = 1;
	}
}

// The quality shown is the texture quality
void FGuiWindowSettings::UpdateButtons()
{
	pResolution->pText->SetText(TEXT("Resolution: ") + FString::FromInt(GEngine->GetGameUserSettings()->GetScreenResolution().X) + TEXT("x") + FString::FromInt(GEngine->GetGameUserSettings()->GetScreenResolution().Y));
	pFullscreen->pText->SetText(FString(TEXT("Fullscreen: ")) + (GEngine->GetGameUserSettings()->GetFullscreenMode() == EWindowMode::Fullscreen ? TEXT("on") : TEXT("off")));
	const int32 nQuality = GEngine->GetGameUserSettings()->ScalabilityQuality.TextureQuality;
	if (nQuality == 0)
	{
		pQuality->pText->SetText(TEXT("Quality: low"));
	}
	else if (nQuality == 1)
	{
		pQuality->pText->SetText(TEXT("Quality: medium"));
	}
	else if (nQuality == 2)
	{
		pQuality->pText->SetText(TEXT("Quality: high"));
	}
	else
	{
		pQuality->pText->SetText(TEXT("Quality: epic"));
	}
	for (int32 i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i]->vPosition.X = GetCenterX() - Buttons[i]->GetCenterX();
	}
}

FGuiPanel::FGuiPanel(UWorld* World)
	: pWorld(World)
{
}

FGuiPanel::~FGuiPanel()
{
	for (int32 i = 0; i < Windows.Num(); i++)
	{
		delete Windows[i];
	}
}

void FGuiPanel::AddWindow(FGuiWindow* pWindow)
{
	pWindow->pPanel = this;
	Windows.Add(pWindow);
}

void FGuiPanel::Draw(AHUD* HUD)
{
	if (Windows.Num() > 0)
	{
		if (!Windows.Last()->bOpaque)
		{
			for (int32 i = 0; i < Windows.Num(); i++)
			{
				Windows[i]->Draw(HUD);
			}
		}
		else
		{
			Windows.Last()->Draw(HUD);
		}
	}
}

// The closed windows are deleted from the lowest (original bug: with two of them closed in the same tick the second
// index is off by one)
void FGuiPanel::Tick(float DeltaTime)
{
	TArray<int32> Closed;
	const int32 nTop = Windows.Num() - 1;
	for (int32 i = nTop; i >= 0; i--)
	{
		if (Windows[i]->nState == 1)
		{
			Closed.Add(i);
		}
		else
		{
			Windows[i]->Tick(DeltaTime);
			if (i == nTop)
			{
				AGestMgr::FindGestMgr()->Empty();
			}
		}
	}
	for (int32 i = Closed.Num() - 1; i >= 0; i--)
	{
		delete Windows[Closed[i]];
		Windows.RemoveAt(Closed[i]);
	}
}
