// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "HUD/HudWidgets.h"
#include "DynamicRHI.h"
#include "Framework/GestMgr.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "GameFramework/GameUserSettings.h"
#include "HelloNeighborRebornGameMode.h"

// The version of DrawText with a separate scale for X and Y is protected in AHUD
struct FHudDrawAccess : public AHUD
{
	typedef void (AHUD::*FDrawText)(const FString&, FVector2D, UFont*, FVector2D, FColor);

	static void Text(AHUD* HUD, const FString& Text, const FVector2D& Position, UFont* Font, const FVector2D& Scale, const FColor& Color)
	{
		FDrawText Function = static_cast<FDrawText>(&FHudDrawAccess::DrawText);
		(HUD->*Function)(Text, Position, Font, Scale, Color);
	}
};

// ---------------------------------------------------------------- Widget

FHudWidget::FHudWidget()
	: Alpha(1.0f)
	, Position(FVector2D::ZeroVector)
	, Scale(1.0f, 1.0f)
	, Parent(nullptr)
	, FixedMin(FVector2D::ZeroVector)
	, FixedMax(FVector2D::ZeroVector)
	, Color(FLinearColor::White)
	, Rotation(0.0f)
	, bFixedSize(false)
	, bVisible(true)
	, bTick(true)
	, bDeleteWithParent(true)
{
}

FHudWidget::~FHudWidget()
{
	for (FHudWidget* Child : Children)
	{
		if (Child && Child->bDeleteWithParent)
		{
			delete Child;
		}
	}
}

FVector2D FHudWidget::GetMin() const
{
	return FVector2D(MAX_FLT, MAX_FLT);
}

FVector2D FHudWidget::GetMax() const
{
	return FVector2D(-MAX_FLT, -MAX_FLT);
}

void FHudWidget::AddChild(FHudWidget* Child)
{
	Child->Parent = this;
	Children.Add(Child);
}

void FHudWidget::RemoveChild(FHudWidget* Child)
{
	Child->Parent = nullptr;
	Children.Remove(Child);
}

void FHudWidget::DrawAll(AHUD* HUD)
{
	if (bVisible)
	{
		Draw(HUD);
		for (int32 Index = 0; Index < Children.Num(); ++Index)
		{
			Children[Index]->DrawAll(HUD);
		}
	}
}

void FHudWidget::TickAll(float DeltaSeconds)
{
	if (bTick)
	{
		for (int32 Index = Children.Num() - 1; Index >= 0; --Index)
		{
			Children[Index]->TickAll(DeltaSeconds);
		}
		Tick(DeltaSeconds);
	}
}

float FHudWidget::GetLeft() const
{
	if (bFixedSize)
	{
		return FixedMin.X * Scale.X;
	}
	float Result = GetMin().X;
	for (const FHudWidget* Child : Children)
	{
		Result = FMath::Min(Result, Child->Position.X + Child->GetLeft());
	}
	return Result * Scale.X;
}

float FHudWidget::GetTop() const
{
	if (bFixedSize)
	{
		return FixedMin.Y * Scale.Y;
	}
	float Result = GetMin().Y;
	for (const FHudWidget* Child : Children)
	{
		Result = FMath::Min(Result, Child->Position.Y + Child->GetTop());
	}
	return Result * Scale.Y;
}

float FHudWidget::GetRight() const
{
	if (bFixedSize)
	{
		return FixedMax.X * Scale.X;
	}
	float Result = GetMax().X;
	for (const FHudWidget* Child : Children)
	{
		Result = FMath::Max(Result, Child->Position.X + Child->GetRight());
	}
	return Result * Scale.X;
}

float FHudWidget::GetBottom() const
{
	if (bFixedSize)
	{
		return FixedMax.Y * Scale.Y;
	}
	float Result = GetMax().Y;
	for (const FHudWidget* Child : Children)
	{
		Result = FMath::Max(Result, Child->Position.Y + Child->GetBottom());
	}
	return Result * Scale.Y;
}

FVector2D FHudWidget::GetScreenPosition() const
{
	return Parent ? Parent->GetScreenPosition() + Parent->Scale * Position : Position;
}

float FHudWidget::GetScreenRotation() const
{
	return Parent ? FMath::Fmod(Parent->GetScreenRotation() + Rotation, 360.0f) : Rotation;
}

FVector2D FHudWidget::GetScreenSize()
{
#if WITH_EDITOR
	// Added: the window for playing in the editor has its own size
	if (GIsEditor && GEngine->GameViewport && GEngine->GameViewport->Viewport)
	{
		const FIntPoint Size = GEngine->GameViewport->Viewport->GetSizeXY();
		return FVector2D(Size.X, Size.Y);
	}
#endif
	// Read only once, like the original. The note on the settings page says that a restart is needed.
	static const FIntPoint Resolution = GEngine->GetGameUserSettings()->GetScreenResolution();
	return FVector2D(Resolution.X, Resolution.Y);
}

void FHudWidget::CenterOnScreen()
{
	const FVector2D Screen = GetScreenSize();
	Position.X = Screen.X * 0.5f - (GetRight() + GetLeft()) * 0.5f;
	Position.Y = Screen.Y * 0.5f - (GetBottom() + GetTop()) * 0.5f;
}

bool FHudWidget::IsHit(const FVector2D& Point) const
{
	const FVector2D Screen = GetScreenPosition();
	return Point.X > Screen.X + GetLeft() && Point.X < Screen.X + GetRight()
		&& Point.Y > Screen.Y + GetTop() && Point.Y < Screen.Y + GetBottom();
}

// ---------------------------------------------------------------- Image

FHudImage::FHudImage()
	: Texture(nullptr)
	, Size(FVector2D::ZeroVector)
	, Offset(FVector2D::ZeroVector)
{
}

void FHudImage::SetTexture(UTexture* NewTexture)
{
	Texture = NewTexture;
	Size = NewTexture ? FVector2D(NewTexture->GetSurfaceWidth(), NewTexture->GetSurfaceHeight()) : FVector2D::ZeroVector;
}

void FHudImage::Draw(AHUD* HUD)
{
	if (!Texture)
	{
		return;
	}

	const FVector2D DrawScale = Parent ? Parent->Scale * Scale : Scale;
	const float DrawAlpha = Parent ? Parent->Alpha * Alpha : Alpha;
	const FVector2D Screen = GetScreenPosition();
	const FVector2D Surface(Texture->GetSurfaceWidth(), Texture->GetSurfaceHeight());
	const FVector2D Min = bFixedSize ? FixedMin : GetMin();
	const FVector2D Max = bFixedSize ? FixedMax : GetMax();
	const FVector2D Pivot((Max.X + Min.X) * 0.5f / (Max.X - Min.X), (Max.Y + Min.Y) * 0.5f / (Max.Y - Min.Y));

	HUD->DrawTexture(Texture,
		(int32)(Offset.X * DrawScale.X + Screen.X), (int32)(Offset.Y * DrawScale.Y + Screen.Y),
		(int32)(Size.X * DrawScale.X), (int32)(Size.Y * DrawScale.Y),
		Offset.X / Surface.X, Offset.Y / Surface.Y, (Offset.X + Size.X) / Surface.X, (Offset.Y + Size.Y) / Surface.Y,
		FLinearColor(1.0f, 1.0f, 1.0f, DrawAlpha), BLEND_Translucent, 1.0f, false, GetScreenRotation(), Pivot);
}

// ---------------------------------------------------------------- Text

FHudText::FHudText()
	: Font(nullptr)
{
}

FVector2D FHudText::GetHalfSize() const
{
	if (!Font)
	{
		return FVector2D::ZeroVector;
	}

	TArray<FString> Lines;
	Text.ParseIntoArray(Lines, TEXT("\n"), false);
	int32 LineHeight = 0;
	int32 MaxWidth = 0;
	for (const FString& Line : Lines)
	{
		int32 Width = 0;
		Font->GetStringHeightAndWidth(Line, LineHeight, Width);
		MaxWidth = FMath::Max(MaxWidth, Width);
	}
	const float Height = Lines.Num() * LineHeight + (Lines.Num() - 1) * LineHeight * 0.5f;
	return FVector2D(MaxWidth, FMath::Max(Height, 0.0f)) * 0.5f;
}

void FHudText::Draw(AHUD* HUD)
{
	if (!Font)
	{
		return;
	}

	FLinearColor DrawColor = Color;
	DrawColor.A = Parent ? Parent->Alpha * Alpha : Alpha;
	const FVector2D DrawScale = Parent ? Parent->Scale * Scale : Scale;
	FHudDrawAccess::Text(HUD, Text, GetScreenPosition() - GetScreenSize() * 0.5f, Font, DrawScale, DrawColor.ToFColor(true));
}

// ---------------------------------------------------------------- Button

FHudButton::FHudButton()
	: State(BTS_Idle)
	, IdleTexture(nullptr)
	, PressedTexture(nullptr)
	, Unknown_88(0)
	, IdleColor(FColor(128, 128, 128))
	, PressedColor(FColor(96, 96, 96))
{
	Image = new FHudImage();
	AddChild(Image);

	Text = new FHudText();
	Text->Color = FLinearColor(FColor(67, 93, 72));
	Image->AddChild(Text);
}

void FHudButton::Draw(AHUD* HUD)
{
	if (IdleTexture && PressedTexture)
	{
		return;
	}

	FLinearColor DrawColor = State == BTS_Pressed ? PressedColor : IdleColor;
	DrawColor.A = Parent ? Parent->Alpha * Alpha : Alpha;
	const FVector2D Screen = Text->GetScreenPosition();
	HUD->DrawRect(DrawColor, Screen.X + Text->GetLeft(), Screen.Y + Text->GetTop(), Text->GetWidth(), Text->GetHeight());
}

void FHudButton::Tick(float DeltaSeconds)
{
	AGestMgr* GestMgr = AGestMgr::Get();
	if (!GestMgr)
	{
		return;
	}

	const FGestButton& Mouse = GestMgr->Buttons[0];
	switch (State)
	{
	case BTS_Idle:
		if (Mouse.Pressed && IsHit(Mouse.Pressed->Position))
		{
			GestMgr->ClearEvents();
			State = BTS_Pressed;
		}
		break;

	case BTS_Pressed:
		if (Mouse.Released)
		{
			State = IsHit(Mouse.Released->Position) ? BTS_Clicked : BTS_Idle;
			GestMgr->ClearEvents();
		}
		else if (!Mouse.Moved || !IsHit(Mouse.Moved->Position))
		{
			State = BTS_Idle;
			GestMgr->ClearEvents();
		}
		break;

	case BTS_Clicked:
		State = BTS_Idle;
		break;
	}
}

// ---------------------------------------------------------------- Pages

FHudPage::FHudPage()
	: Unused_60(0)
	, Pages(nullptr)
	, bRemove(0)
	, bUnused_74(false)
	, bOnlyPage(true)
{
}

void FHudPage::InitFrame(bool bInGame)
{
	bFixedSize = true;
	FixedMax = FVector2D(700.0f, 500.0f);
	CenterOnScreen();
	Alpha = bInGame ? 200.0f / 255.0f : 128.0f / 255.0f;
}

void FHudPage::DrawFrame(AHUD* HUD, bool bInGame)
{
	const uint8 Grey = bInGame ? 0 : 16;
	const FLinearColor DrawColor(FColor(Grey, Grey, Grey, (uint8)(int32)(Alpha * 255.0f)));
	const FVector2D Screen = GetScreenPosition();
	HUD->DrawRect(DrawColor, Screen.X + GetLeft(), Screen.Y + GetTop(), GetWidth(), GetHeight());
}

void FHudPage::PlaceButtons(const TArray<FHudButton*>& Buttons, float Top)
{
	float ButtonsHeight = 0.0f;
	for (const FHudButton* Button : Buttons)
	{
		ButtonsHeight += Button->GetHeight();
	}
	const float Gap = (GetBottom() - Top - ButtonsHeight) / (Buttons.Num() + 1);

	for (FHudButton* Button : Buttons)
	{
		Button->Position.X = (GetLeft() + GetRight()) * 0.5f - (Button->GetLeft() + Button->GetRight()) * 0.5f;
		Button->Position.Y = Top + Gap - Button->GetTop();
		AddChild(Button);
		Top = Button->Position.Y + Button->GetBottom();
	}
}

FHudPages::FHudPages(UWorld* InWorld)
	: World(InWorld)
{
}

FHudPages::~FHudPages()
{
	for (FHudPage* Page : Pages)
	{
		delete Page;
	}
}

void FHudPages::Add(FHudPage* Page)
{
	Page->Pages = this;
	Pages.Add(Page);
}

void FHudPages::Tick(float DeltaSeconds)
{
	// From top to bottom; only the top page gets the mouse
	TArray<FHudPage*> Removed;
	const int32 TopIndex = Pages.Num() - 1;
	for (int32 Index = TopIndex; Index >= 0; --Index)
	{
		FHudPage* Page = Pages[Index];
		if (Page->bRemove == 1)
		{
			Removed.Add(Page);
			continue;
		}

		Page->TickAll(DeltaSeconds);
		if (Index == TopIndex)
		{
			if (AGestMgr* GestMgr = AGestMgr::Get())
			{
				GestMgr->ClearEvents();
			}
		}
	}

	for (FHudPage* Page : Removed)
	{
		Pages.Remove(Page);
		delete Page;
	}
}

void FHudPages::Draw(AHUD* HUD)
{
	if (Pages.Num() == 0)
	{
		return;
	}

	if (Pages.Last()->bOnlyPage)
	{
		Pages.Last()->DrawAll(HUD);
	}
	else
	{
		for (FHudPage* Page : Pages)
		{
			Page->DrawAll(HUD);
		}
	}
}

// ---------------------------------------------------------------- Main menu

static FHudButton* NewMenuButton(UFont* Font, const TCHAR* Label)
{
	FHudButton* Button = new FHudButton();
	Button->Text->Font = Font;
	Button->Text->Text = Label;
	Button->Text->Color = FLinearColor(FColor::White);
	Button->Alpha = 0.5f;
	return Button;
}

FHudMenuPage::FHudMenuPage(UFont* InNormalFont, UFont* InSmallFont, bool bInIsInGame)
	: Action(0)
	, bInGame(bInIsInGame ? 1 : 0)
	, NormalFont(InNormalFont)
	, SmallFont(InSmallFont)
	, NewGameButton(nullptr)
	, LoadButton(nullptr)
	, ResumeButton(nullptr)
	, ExitButton(nullptr)
	, SettingsButton(nullptr)
{
	InitFrame(bInIsInGame);

	if (bInGame)
	{
		ResumeButton = AddButton(TEXT("Resume"));
	}
	NewGameButton = AddButton(TEXT("New Game"));
	if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*AHelloNeighborRebornGameMode::GetSaveFilename()))
	{
		LoadButton = AddButton(TEXT("Load"));
	}
	SettingsButton = AddButton(TEXT("Settings"));
	ExitButton = AddButton(TEXT("Exit"));
	PlaceButtons(Buttons, GetTop());
}

FHudButton* FHudMenuPage::AddButton(const TCHAR* Label)
{
	FHudButton* Button = NewMenuButton(NormalFont, Label);
	Buttons.Add(Button);
	return Button;
}

void FHudMenuPage::Draw(AHUD* HUD)
{
	DrawFrame(HUD, bInGame != 0);
}

void FHudMenuPage::Tick(float DeltaSeconds)
{
	if (Action == 1)
	{
		IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
		const FString Filename = AHelloNeighborRebornGameMode::GetSaveFilename();
		if (PlatformFile.FileExists(*Filename))
		{
			PlatformFile.DeleteFile(*Filename);
		}
		UGameplayStatics::OpenLevel(Pages->World, TEXT("Gameplay"));
		return;
	}
	if (Action == 2)
	{
		UGameplayStatics::OpenLevel(Pages->World, TEXT("Gameplay"));
		AHelloNeighborRebornGameMode::PendingLoad = AHelloNeighborRebornGameMode::GetSaveFilename();
		return;
	}

	if (NewGameButton && NewGameButton->State == BTS_Clicked)
	{
		bVisible = false;
		Action = 1;
	}
	if (LoadButton && LoadButton->State == BTS_Clicked)
	{
		bVisible = false;
		Action = 2;
	}
	if (ExitButton && ExitButton->State == BTS_Clicked)
	{
		if (APlayerController* PlayerController = Pages->World->GetFirstPlayerController())
		{
			PlayerController->ConsoleCommand(TEXT("quit"));
		}
	}
	if (SettingsButton && SettingsButton->State == BTS_Clicked)
	{
		Pages->Add(new FHudSettingsPage(NormalFont, SmallFont, bInGame != 0));
	}
	else if (ResumeButton && ResumeButton->State == BTS_Clicked)
	{
		bRemove = 1;
	}
}

// ---------------------------------------------------------------- Settings

FHudSettingsPage::FHudSettingsPage(UFont* InNormalFont, UFont* InSmallFont, bool bInIsInGame)
	: bInGame(bInIsInGame ? 1 : 0)
{
	InitFrame(bInIsInGame);

	Note = new FHudText();
	Note->Font = InSmallFont;
	Note->Text = TEXT("Screen settings will apply after restart");
	Note->Position.X = (GetLeft() + GetRight()) * 0.5f - (Note->GetLeft() + Note->GetRight()) * 0.5f;
	Note->Position.Y = GetTop() + 5.0f - Note->GetTop();
	AddChild(Note);

	for (int32 Index = 0; Index < 4; ++Index)
	{
		Buttons.Add(NewMenuButton(InNormalFont, TEXT("")));
	}
	QualityButton = Buttons[0];
	ResolutionButton = Buttons[1];
	FullscreenButton = Buttons[2];
	BackButton = Buttons[3];
	BackButton->Text->Text = TEXT("Back");

	UpdateLabels();
	PlaceButtons(Buttons, Note->Position.Y + Note->GetBottom());
}

void FHudSettingsPage::UpdateLabels()
{
	const UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	const FIntPoint Resolution = Settings->GetScreenResolution();
	ResolutionButton->Text->Text = FString::Printf(TEXT("Resolution: %dx%d"), Resolution.X, Resolution.Y);
	FullscreenButton->Text->Text = FString(TEXT("Fullscreen: ")) + (Settings->GetFullscreenMode() == EWindowMode::Fullscreen ? TEXT("on") : TEXT("off"));

	switch (Settings->ScalabilityQuality.TextureQuality)
	{
	case 0: QualityButton->Text->Text = TEXT("Quality: low"); break;
	case 1: QualityButton->Text->Text = TEXT("Quality: medium"); break;
	case 2: QualityButton->Text->Text = TEXT("Quality: high"); break;
	default: QualityButton->Text->Text = TEXT("Quality: epic"); break;
	}

	for (FHudButton* Button : Buttons)
	{
		Button->Position.X = (GetLeft() + GetRight()) * 0.5f - (Button->GetLeft() + Button->GetRight()) * 0.5f;
	}
}

void FHudSettingsPage::Draw(AHUD* HUD)
{
	DrawFrame(HUD, bInGame != 0);
}

FIntPoint FHudSettingsPage::GetNextResolution()
{
	const FIntPoint Current = GEngine->GetGameUserSettings()->GetScreenResolution();
	FScreenResolutionArray Resolutions;
	RHIGetAvailableResolutions(Resolutions, false);

	// The next bigger one
	FIntPoint Best(-1, -1);
	int32 BestDifference = 0;
	for (const FScreenResolutionRHI& Resolution : Resolutions)
	{
		const FIntPoint Size(Resolution.Width, Resolution.Height);
		if (Size.X >= Current.X && Size.Y >= Current.Y && Size.X >= 800 && Size.Y >= 600 && Size != Current)
		{
			const int32 Difference = (Size.X - Current.X) * 10000 + Size.Y - Current.Y;
			if (Best.X <= 0 || Difference < BestDifference)
			{
				Best = Size;
				BestDifference = Difference;
			}
		}
	}
	if (Best.X > 0)
	{
		return Best;
	}

	// Or the smallest one again
	for (const FScreenResolutionRHI& Resolution : Resolutions)
	{
		const FIntPoint Size(Resolution.Width, Resolution.Height);
		if (Size.X >= 800 && Size.Y >= 600 && (Best.X <= 0 || Size.X < Best.X || (Size.X == Best.X && Size.Y < Best.Y)))
		{
			Best = Size;
		}
	}
	return Best;
}

void FHudSettingsPage::Tick(float DeltaSeconds)
{
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	if (ResolutionButton->State == BTS_Clicked)
	{
		Settings->SetScreenResolution(GetNextResolution());
		UpdateLabels();
	}
	else if (FullscreenButton->State == BTS_Clicked)
	{
		Settings->SetFullscreenMode(Settings->GetFullscreenMode() == EWindowMode::Fullscreen ? EWindowMode::Windowed : EWindowMode::Fullscreen);
		UpdateLabels();
	}
	else if (QualityButton->State == BTS_Clicked)
	{
		const int32 Quality = Settings->ScalabilityQuality.TextureQuality + 1;
		Settings->ScalabilityQuality.SetFromSingleQualityLevel(Quality > 3 ? 0 : Quality);
		UpdateLabels();
	}
	else if (BackButton->State == BTS_Clicked)
	{
		Scalability::SaveState(GGameUserSettingsIni);
		Scalability::SetQualityLevels(Settings->ScalabilityQuality);
		Settings->SaveSettings();
		bRemove = 1;
	}
}

// ---------------------------------------------------------------- Inventory

FHudInventoryPage::FHudInventoryPage()
	: Inventory(nullptr)
	, GrowSlot(-1)
	, GrowState(0)
{
	Back = new FHudImage();
	AddChild(Back);
	Back->SetTexture(Cast<UTexture>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, TEXT("Texture'/Game/gui/inventory.inventory'"), nullptr, LOAD_NoWarn | LOAD_Quiet)));

	const float CenterX = (Back->GetLeft() + Back->GetRight()) * 0.5f;
	const float CenterY = (Back->GetTop() + Back->GetBottom()) * 0.5f;
	const FVector2D SlotPositions[4] =
	{
		FVector2D(CenterX, Back->GetTop() + 40.0f),
		FVector2D(Back->GetLeft() + 40.0f, CenterY),
		FVector2D(Back->GetRight() - 40.0f, CenterY),
		FVector2D(CenterX, Back->GetBottom() - 40.0f),
	};
	for (int32 Slot = 0; Slot < 4; ++Slot)
	{
		Slots[Slot] = new FHudWidget();
		Slots[Slot]->Position = SlotPositions[Slot];
		Back->AddChild(Slots[Slot]);
		Icons[Slot] = new FHudImage();
		Slots[Slot]->AddChild(Icons[Slot]);
	}
}

void FHudInventoryPage::Tick(float DeltaSeconds)
{
	if (!Inventory)
	{
		AHuman* Human = AHuman::Get();
		Inventory = Human ? Human->InventoryComponent : nullptr;
		return;
	}

	if (GrowState == 1)
	{
		FVector2D& SlotScale = Slots[GrowSlot]->Scale;
		if (FMath::Abs(1.2f - SlotScale.X) <= DeltaSeconds * 2.0f)
		{
			SlotScale = FVector2D(1.2f, 1.2f);
			GrowState = 2;
		}
		else
		{
			SlotScale.X += DeltaSeconds * 2.0f;
			SlotScale.Y = SlotScale.X;
		}
	}

	if (Items != Inventory->Items)
	{
		Items.SetNumZeroed(FMath::Min(Inventory->Items.Num(), 4));
		for (int32 Slot = 0; Slot < Items.Num(); ++Slot)
		{
			Items[Slot] = Inventory->Items[Slot];
			Icons[Slot]->SetTexture(Items[Slot] ? Items[Slot]->FlatComponent->ItemIcon : nullptr);
			Icons[Slot]->Position.X = (Icons[Slot]->GetLeft() + Icons[Slot]->GetRight()) * -0.5f;
			Icons[Slot]->Position.Y = (Icons[Slot]->GetTop() + Icons[Slot]->GetBottom()) * -0.5f;
		}
	}
}
