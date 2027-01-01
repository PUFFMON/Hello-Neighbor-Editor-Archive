// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

class AFlatActor;
class AHUD;
class UFont;
class UInventoryComponent;
class UTexture;

/**
 * Small classes of the original for pictures, texts, buttons and pages on the HUD. They are plain C++, not UMG.
 * The class names are not the original ones.
 *
 * A widget lies relative to its parent. GetMin and GetMax say how big it is around its own position.
 */
class FHudWidget
{
public:
	FHudWidget();
	virtual ~FHudWidget();

	virtual void Draw(AHUD* HUD) {}
	virtual void Tick(float DeltaSeconds) {}
	virtual FVector2D GetMin() const;
	virtual FVector2D GetMax() const;

	void AddChild(FHudWidget* Child);
	void RemoveChild(FHudWidget* Child);

	/** The widget and everything on it, unless it is hidden. */
	void DrawAll(AHUD* HUD);
	void TickAll(float DeltaSeconds);

	// With the children
	float GetLeft() const;
	float GetTop() const;
	float GetRight() const;
	float GetBottom() const;
	float GetWidth() const { return GetRight() - GetLeft(); }
	float GetHeight() const { return GetBottom() - GetTop(); }

	FVector2D GetScreenPosition() const;
	float GetScreenRotation() const;

	/** The resolution from the game settings, like the original. */
	static FVector2D GetScreenSize();

	void CenterOnScreen();

	/** Is this point of the screen inside the widget? */
	bool IsHit(const FVector2D& Point) const;

	float Alpha;
	FVector2D Position;
	FVector2D Scale;
	TArray<FHudWidget*> Children;
	FHudWidget* Parent;

	/** Only used with bFixedSize. */
	FVector2D FixedMin;
	FVector2D FixedMax;
	FLinearColor Color;
	float Rotation;
	bool bFixedSize;
	bool bVisible;
	bool bTick;
	bool bDeleteWithParent;
};

class FHudImage : public FHudWidget
{
public:
	FHudImage();
	virtual void Draw(AHUD* HUD) override;
	virtual FVector2D GetMin() const override { return Offset; }
	virtual FVector2D GetMax() const override { return Offset + Size; }

	void SetTexture(UTexture* NewTexture);

	UTexture* Texture;
	FVector2D Size;

	/** Cuts the left and upper part of the picture off. */
	FVector2D Offset;
};

/** Text around its position, not to the right of it. */
class FHudText : public FHudWidget
{
public:
	FHudText();
	virtual void Draw(AHUD* HUD) override;
	virtual FVector2D GetMin() const override { return GetHalfSize() * -1.0f; }
	virtual FVector2D GetMax() const override { return GetHalfSize(); }

	UFont* Font;
	FString Text;

private:
	FVector2D GetHalfSize() const;
};

enum EHudButtonState
{
	BTS_Idle,
	BTS_Pressed,

	/** Only for one frame. */
	BTS_Clicked,
};

class FHudButton : public FHudWidget
{
public:
	FHudButton();
	virtual void Draw(AHUD* HUD) override;
	virtual void Tick(float DeltaSeconds) override;

	EHudButtonState State;
	FHudImage* Image;

	/** Lies on the image. */
	FHudText* Text;

	/** With both pictures there would be no grey box behind the text. Never set in Alpha 1. */
	UTexture* IdleTexture;
	UTexture* PressedTexture;
	int64 Unknown_88;
	FLinearColor IdleColor;
	FLinearColor PressedColor;
};

class FHudPages;

class FHudPage : public FHudWidget
{
public:
	FHudPage();

	/** Nothing uses it. */
	int64 Unused_60;
	FHudPages* Pages;

	/** Taken away and deleted with the next tick. */
	int32 bRemove;
	bool bUnused_74;

	/** Pages below this one are not drawn. */
	bool bOnlyPage;

protected:
	/** In the middle of the screen, black (in the game) or dark grey. */
	void InitFrame(bool bInGame);
	void DrawFrame(AHUD* HUD, bool bInGame);

	/** Spreads the buttons evenly below Top and adds them to the page. */
	void PlaceButtons(const TArray<FHudButton*>& Buttons, float Top);
};

/** Open pages, the last one is on top. */
class FHudPages
{
public:
	FHudPages(UWorld* InWorld);
	~FHudPages();

	void Add(FHudPage* Page);
	void Tick(float DeltaSeconds);
	void Draw(AHUD* HUD);

	TArray<FHudPage*> Pages;
	UWorld* World;
};

/** New Game, Load, Settings and Exit. With bInGame there is also Resume, but nothing in Alpha 1 opens the menu in the game. */
class FHudMenuPage : public FHudPage
{
public:
	FHudMenuPage(UFont* InNormalFont, UFont* InSmallFont, bool bInGame);
	virtual void Draw(AHUD* HUD) override;
	virtual void Tick(float DeltaSeconds) override;

	/** 1 = new game, 2 = load. Done one frame after the click, when the menu is hidden. */
	int32 Action;
	int32 bInGame;
	UFont* NormalFont;
	UFont* SmallFont;
	TArray<FHudButton*> Buttons;
	FHudButton* NewGameButton;

	/** nullptr without a save file. */
	FHudButton* LoadButton;
	FHudButton* ResumeButton;
	FHudButton* ExitButton;
	FHudButton* SettingsButton;

private:
	FHudButton* AddButton(const TCHAR* Label);
};

class FHudSettingsPage : public FHudPage
{
public:
	FHudSettingsPage(UFont* InNormalFont, UFont* InSmallFont, bool bInGame);
	virtual void Draw(AHUD* HUD) override;
	virtual void Tick(float DeltaSeconds) override;

	int32 bInGame;
	TArray<FHudButton*> Buttons;
	FHudButton* ResolutionButton;
	FHudButton* FullscreenButton;
	FHudButton* BackButton;
	FHudButton* QualityButton;
	FHudText* Note;

private:
	void UpdateLabels();
	static FIntPoint GetNextResolution();
};

/** The older inventory with four slots. The player uses the UInventory widget, so its slots always stay empty. */
class FHudInventoryPage : public FHudWidget
{
public:
	FHudInventoryPage();
	virtual void Tick(float DeltaSeconds) override;

	UInventoryComponent* Inventory;

	/** What the pictures show right now. */
	TArray<AFlatActor*> Items;
	FHudImage* Back;

	/** Top, left, right, bottom. */
	FHudWidget* Slots[4];
	FHudImage* Icons[4];
	int32 GrowSlot;

	/** 1 = a slot grows, 2 = done. */
	int32 GrowState;
};
