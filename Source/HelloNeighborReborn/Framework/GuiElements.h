#pragma once

#include "Framework/GuiNode.h"

class AFlatActor;
class AHuman;
class ASosed;
class UFont;
class UInventoryComponent;
class UTexture;
class UWorld;
class FGuiPanel;

class HELLONEIGHBORREBORN_API FGuiRect : public FGuiNode
{
public:
	FGuiRect();

	virtual void OnDraw(AHUD* HUD) override;
};

class HELLONEIGHBORREBORN_API FGuiText : public FGuiNode
{
public:
	FGuiText();

	virtual void OnDraw(AHUD* HUD) override;
	virtual FVector2D OnGetMin() const override;
	virtual FVector2D OnGetMax() const override;

	void SetText(const FString& Text)
	{
		strText = Text;
	}
	FVector2D CalcStringSize() const;

	UFont* pFont;
	FString strText;
};

class HELLONEIGHBORREBORN_API FGuiTexture : public FGuiNode
{
public:
	FGuiTexture();

	virtual void OnDraw(AHUD* HUD) override;
	virtual FVector2D OnGetMin() const override;
	virtual FVector2D OnGetMax() const override;

	void SetTexture(UTexture* Texture);

	UTexture* pTexture;
	FVector2D vSize;
	FVector2D vOffset;
};

class HELLONEIGHBORREBORN_API FGuiButton : public FGuiNode
{
public:
	FGuiButton();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;
	virtual FVector2D OnGetMin() const override;
	virtual FVector2D OnGetMax() const override;

	void SetTextures(UTexture* NormalTexture, UTexture* PressedTexture, const FVector2D& Size);
	void SetMenuStyle(float MinWidth);

	int32 nState;
	FGuiTexture* pImage;
	FGuiText* pText;
	UTexture* pNormalTexture;
	UTexture* pPressedTexture;
	FVector2D vSize;
	FLinearColor NormalColor;
	FLinearColor PressedColor;
	FVector2D vPad = FVector2D::ZeroVector;
	float fMinWidth = 0.0f;
	FLinearColor HoverColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
	FLinearColor AccentColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
};

namespace HNMenuStyle
{
	const FLinearColor Panel(0.012f, 0.012f, 0.016f, 0.80f);
	const FLinearColor Edge(0.06f, 0.06f, 0.07f, 1.0f);
	const FLinearColor Accent(0.78f, 0.16f, 0.09f, 1.0f);
	const FLinearColor Button(0.05f, 0.05f, 0.06f, 0.9f);
	const FLinearColor Hover(0.16f, 0.07f, 0.05f, 0.95f);
	const FLinearColor Pressed(0.42f, 0.09f, 0.05f, 1.0f);
	void DrawWindow(AHUD* HUD, const FVector2D& Min, const FVector2D& Size, const FString& Title, UFont* TitleFont);
}

class HELLONEIGHBORREBORN_API FGuiInventory : public FGuiNode
{
public:
	FGuiInventory();
	virtual ~FGuiInventory();

	virtual void OnTick(float DeltaTime) override;

	void Hide()
	{
		if (bVisible)
		{
			nSelectState = 0;
			nSelectedSlot = -1;
			bVisible = false;
		}
	}

	UInventoryComponent* pInventoryComponent;
	TArray<AFlatActor*> Items;
	FGuiTexture* pBackground;
	FGuiNode* pSlots[4];
	FGuiTexture* pIcons[4];
	int32 nSelectedSlot;
	int32 nSelectState;
};

class HELLONEIGHBORREBORN_API FGuiMap : public FGuiNode
{
public:
	FGuiMap();
	virtual ~FGuiMap();

	virtual void OnTick(float DeltaTime) override;

	ASosed* pSosed;
	AHuman* pHuman;
	FGuiTexture* pFloor1;
	FGuiTexture* pFloor2;
	FGuiRect* pHumanDot;
	FGuiRect* pSosedDot;
};

class HELLONEIGHBORREBORN_API FGuiWindow : public FGuiNode
{
public:
	FGuiWindow(UObject* Owner, bool Modal);
	explicit FGuiWindow(bool Modal);

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	UObject* pOwner;
	FGuiPanel* pPanel;
	int32 nState;
	bool bModal;
	bool bOpaque;
};

class HELLONEIGHBORREBORN_API FGuiWindowMain : public FGuiWindow
{
public:
	FGuiWindowMain(UFont* NormalFont, UFont* SmallFont, bool Pause);
	virtual ~FGuiWindowMain();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	int32 nAction;
	bool bPause;
	UFont* pNormalFont;
	UFont* pSmallFont;
	TArray<FGuiButton*> Buttons;
	FGuiButton* pNewGame;
	FGuiButton* pLoad;
	FGuiButton* pResume;
	FGuiButton* pExit;
	FGuiButton* pSettings;
};

class HELLONEIGHBORREBORN_API FGuiWindowSettings : public FGuiWindow
{
public:
	FGuiWindowSettings(UFont* NormalFont, UFont* SmallFont, bool Pause);
	virtual ~FGuiWindowSettings();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	void UpdateButtons();

	bool bPause;
	TArray<FGuiButton*> Buttons;
	FGuiButton* pResolution;
	FGuiButton* pFullscreen;
	FGuiButton* pBack;
	FGuiButton* pQuality;
	FGuiText* pNote;
};

class HELLONEIGHBORREBORN_API FGuiPanel
{
public:
	explicit FGuiPanel(UWorld* World);
	~FGuiPanel();

	void AddWindow(FGuiWindow* pWindow);
	void Draw(AHUD* HUD);
	void Tick(float DeltaTime);

	TArray<FGuiWindow*> Windows;
	UWorld* pWorld;
};
