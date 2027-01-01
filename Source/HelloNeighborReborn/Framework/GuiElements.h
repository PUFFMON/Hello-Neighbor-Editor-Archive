// The elements of the canvas HUDs built on FGuiNode (not reflected in the original): AGameplayHUD shows the inventory
// and the floor map, AMainmenuHUD a panel of windows (the main menu and the settings).
// Sizes in the original: rect 0x60, text 0x78, texture 0x78, button 0xB0, inventory 0xC8, map 0x90, window 0x78,
// main window 0xC8, settings window 0xB8, panel 0x18 (no vtable).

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

// A rectangle filled with the node's color at its own opacity over its own bounds
class HELLONEIGHBORREBORN_API FGuiRect : public FGuiNode
{
public:
	FGuiRect();

	virtual void OnDraw(AHUD* HUD) override;
};

// A text centered on the node's position (lines separated by "\n")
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
	// The size of the text: the widest line, the lines' height (the height of "H") with half a line between them
	FVector2D CalcStringSize() const;

	UFont* pFont;   // 0x60
	FString strText;   // 0x68
};

// A texture: vSize is the size of the texture, vOffset the top left corner of the image in the node's space
class HELLONEIGHBORREBORN_API FGuiTexture : public FGuiNode
{
public:
	FGuiTexture();

	virtual void OnDraw(AHUD* HUD) override;
	virtual FVector2D OnGetMin() const override;
	virtual FVector2D OnGetMax() const override;

	void SetTexture(UTexture* Texture);

	UTexture* pTexture;   // 0x60
	FVector2D vSize;   // 0x68
	FVector2D vOffset;   // 0x70
};

// A button of the menus: a texture with a text centered on it; pressed with the left mouse button over it, clicked when
// released over it (state 2 for one tick). Without both textures the text's bounds are filled with the normal or the
// pressed color.
class HELLONEIGHBORREBORN_API FGuiButton : public FGuiNode
{
public:
	FGuiButton();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	// The textures and the size of the image (the normal texture shown); the text centered on it again
	void SetTextures(UTexture* NormalTexture, UTexture* PressedTexture, const FVector2D& Size);

	// 0 normal, 1 pressed, 2 clicked
	int32 nState;   // 0x60
	FGuiTexture* pImage;   // 0x68
	FGuiText* pText;   // 0x70
	UTexture* pNormalTexture;   // 0x78
	UTexture* pPressedTexture;   // 0x80
	FVector2D vSize;   // 0x88
	FLinearColor NormalColor;   // 0x90
	FLinearColor PressedColor;   // 0xA0
};

// The inventory of the player around the cross: a background with four slots (top, left, right, bottom) showing the
// icons of the objects in the inventory component of the player
class HELLONEIGHBORREBORN_API FGuiInventory : public FGuiNode
{
public:
	FGuiInventory();
	virtual ~FGuiInventory();

	virtual void OnTick(float DeltaTime) override;

	// Hides it (the selection reset)
	void Hide()
	{
		if (bVisible)
		{
			nSelectState = 0;
			nSelectedSlot = -1;
			bVisible = false;
		}
	}

	UInventoryComponent* pInventoryComponent;   // 0x60
	// The objects of the inventory as shown
	TArray<AFlatActor*> Items;   // 0x68
	FGuiTexture* pBackground;   // 0x78
	FGuiNode* pSlots[4];   // 0x80
	FGuiTexture* pIcons[4];   // 0xA0
	int32 nSelectedSlot;   // 0xC0
	// 1: the selected slot grows, 2: it has grown
	int32 nSelectState;   // 0xC4
};

// The map of the house (ticked, never drawn): the floor of the player (floor_1 up to 300 high, else floor_2) with a
// dot for the player (green, hidden off the map) and one for the Neighbor (red) on the floor each of them is on
class HELLONEIGHBORREBORN_API FGuiMap : public FGuiNode
{
public:
	FGuiMap();
	virtual ~FGuiMap();

	virtual void OnTick(float DeltaTime) override;

	ASosed* pSosed;   // 0x60
	AHuman* pHuman;   // 0x68
	FGuiTexture* pFloor1;   // 0x70
	FGuiTexture* pFloor2;   // 0x78
	FGuiRect* pHumanDot;   // 0x80
	FGuiRect* pSosedDot;   // 0x88
};

// A window of a panel (FGuiPanel::AddWindow): deleted by the panel once its state is 1
class HELLONEIGHBORREBORN_API FGuiWindow : public FGuiNode
{
public:
	FGuiWindow(UObject* Owner, bool Modal);
	explicit FGuiWindow(bool Modal);

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	// Never read
	UObject* pOwner;   // 0x60
	FGuiPanel* pPanel;   // 0x68
	// 1: closed
	int32 nState;   // 0x70
	// Never read
	bool bModal;   // 0x74
	// While it is on top, only this window is drawn
	bool bOpaque;   // 0x75
};

// The main menu (or the pause menu): Resume (paused), New Game, Load (a saved game exists), Settings, Exit, one under
// the other in the middle of the screen
class HELLONEIGHBORREBORN_API FGuiWindowMain : public FGuiWindow
{
public:
	FGuiWindowMain(UFont* NormalFont, UFont* SmallFont, bool Pause);
	virtual ~FGuiWindowMain();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	// 1 a new game (the saved game deleted), 2 the saved game loaded: done the tick after the window was hidden
	int32 nAction;   // 0x78
	bool bPause;   // 0x7C
	UFont* pNormalFont;   // 0x80
	UFont* pSmallFont;   // 0x88
	TArray<FGuiButton*> Buttons;   // 0x90
	FGuiButton* pNewGame;   // 0xA0
	FGuiButton* pLoad;   // 0xA8
	FGuiButton* pResume;   // 0xB0
	FGuiButton* pExit;   // 0xB8
	FGuiButton* pSettings;   // 0xC0
};

// The settings: the screen resolution, the fullscreen mode and the quality (saved and applied with Back)
class HELLONEIGHBORREBORN_API FGuiWindowSettings : public FGuiWindow
{
public:
	FGuiWindowSettings(UFont* NormalFont, UFont* SmallFont, bool Pause);
	virtual ~FGuiWindowSettings();

	virtual void OnDraw(AHUD* HUD) override;
	virtual void OnTick(float DeltaTime) override;

	// The buttons' texts from the game user settings, the buttons centered again
	void UpdateButtons();

	bool bPause;   // 0x78
	TArray<FGuiButton*> Buttons;   // 0x80
	FGuiButton* pResolution;   // 0x90
	FGuiButton* pFullscreen;   // 0x98
	FGuiButton* pBack;   // 0xA0
	FGuiButton* pQuality;   // 0xA8
	// "Screen settings will apply after restart"
	FGuiText* pNote;   // 0xB0
};

// The windows of the main menu HUD, the last one on top: drawn from the first (only the top one when it is opaque),
// ticked from the top (the mouse events are used up by the top one; the closed ones deleted)
class HELLONEIGHBORREBORN_API FGuiPanel
{
public:
	explicit FGuiPanel(UWorld* World);
	~FGuiPanel();

	void AddWindow(FGuiWindow* pWindow);
	void Draw(AHUD* HUD);
	void Tick(float DeltaTime);

	TArray<FGuiWindow*> Windows;   // 0x0
	UWorld* pWorld;   // 0x10
};
