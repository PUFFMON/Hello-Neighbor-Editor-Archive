// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/TasksPaper.h"
#include "CanvasItem.h"
#include "CanvasTypes.h"
#include "Engine/TextureRenderTarget2D.h"

ATasksPaper::ATasksPaper()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetMobility(EComponentMobility::Movable);
	PrimaryActorTick.bCanEverTick = true;
}

void ATasksPaper::BeginPlay()
{
	Super::BeginPlay();

	TextureRenderTarget2D = NewObject<UTextureRenderTarget2D>(this);
	TextureRenderTarget2D->ClearColor = FLinearColor::Black;
	TextureRenderTarget2D->InitAutoFormat(512, 512);
	TextureRenderTarget2D->UpdateResourceImmediate(true);

	DynamicMaterial = Material ? UMaterialInstanceDynamic::Create(Material, this) : nullptr;
	if (DynamicMaterial)
	{
		DynamicMaterial->SetTextureParameterValue(TEXT("Texture"), TextureRenderTarget2D);
		StaticMeshComponent->SetMaterial(MaterialIndex, DynamicMaterial);
	}
}

void ATasksPaper::SetTask(int32 Index, bool bDone)
{
	if (Index >= Done.Num())
	{
		Done.SetNumZeroed(Index + 1);
	}
	Done[Index] = bDone;
}

void ATasksPaper::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!TextureRenderTarget2D)
	{
		return;
	}

	FTextureRenderTargetResource* Target = TextureRenderTarget2D->GameThread_GetRenderTargetResource();
	if (!Target)
	{
		return;
	}
	FCanvas Canvas(Target, nullptr, GetWorld(), GMaxRHIFeatureLevel);
	Canvas.Clear(FLinearColor::White);
	if (BackTexture)
	{
		FCanvasTileItem Tile(FVector2D::ZeroVector, BackTexture->Resource, FVector2D(12.0f, 12.0f), FLinearColor::White);
		Canvas.DrawItem(Tile);
	}

	if (Font)
	{
		static const TCHAR* const Lines[] =
		{
			TEXT("Pack up"),
			TEXT("Find the place"),
			TEXT("Unpack stuff"),
			TEXT("Turn on electricity"),
			TEXT("Check inside"),
			TEXT("Move stuff inside"),
			TEXT("Take a nap"),
		};
		for (int32 Index = 0; Index < ARRAY_COUNT(Lines); ++Index)
		{
			int32 Height = 0;
			int32 Width = 0;
			Font->GetStringHeightAndWidth(Lines[Index], Height, Width);
			const FVector2D Position(40.0f, (Height + 5) * Index + 60);
			FCanvasTextItem TextItem(Position, FText::FromString(Lines[Index]), Font, FLinearColor::Black);
			Canvas.DrawItem(TextItem);

			if (Done.IsValidIndex(Index) && Done[Index])
			{
				const float Y = Position.Y + Height / 2;
				FCanvasLineItem Line(FVector2D(Position.X, Y), FVector2D(Position.X + Width, Y));
				Line.LineThickness = 3.0f;
				Line.SetColor(FLinearColor::Black);
				Canvas.DrawItem(Line);
			}
		}
	}
	Canvas.Flush_GameThread();
}
