#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/TasksPaper.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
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
	DynamicMaterial = UMaterialInstanceDynamic::Create(Material, this);
	DynamicMaterial->SetTextureParameterValue(TEXT("Texture"), TextureRenderTarget2D);
	StaticMeshComponent->SetMaterial(MaterialIndex, DynamicMaterial);
}

void ATasksPaper::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!TextureRenderTarget2D)
	{
		return;
	}
	FCanvas Canvas(TextureRenderTarget2D->GameThread_GetRenderTargetResource(), NULL, 0.0f, 0.0f, 0.0f, GMaxRHIFeatureLevel);
	Canvas.Clear(FLinearColor(FColor::White));
	if (BackTexture)
	{
		FCanvasTileItem TileItem(FVector2D::ZeroVector, BackTexture->CreateResource(), FVector2D(12.0f, 12.0f), FLinearColor::White);
		Canvas.DrawItem(TileItem, FVector2D::ZeroVector);
	}
	// the tasks one under the other, 5 apart
	FVector2D vPosition(40.0f, 60.0f);
	for (int32 i = 0; i < Tasks.Num(); i++)
	{
		FString Text = Tasks[i].String.ToString();
		int32 nLines = 1;
		for (int32 j = 0; j < Text.Len(); j++)
		{
			if (Text[j] == '\n')
			{
				nLines++;
			}
		}
		int32 Height, Width;
		Font->GetStringHeightAndWidth(Tasks[i].String.ToString(), Height, Width);
		Height = (Height + 5) * nLines - 5;
		if (nLines > 1)
		{
			// the widest line (as the original measures them: only the last line is taken whole)
			Width = 0;
			int32 nStart = 0;
			for (int32 j = 0; j < Text.Len(); j++)
			{
				if (Text[j] == '\n' || j == Text.Len() - 1)
				{
					if (j == Text.Len() - 1)
					{
						j++;
					}
					else
					{
						nStart = j + 1;
					}
					FString Line = Text.Mid(nStart, j - nStart);
					int32 LineHeight, LineWidth;
					Font->GetStringHeightAndWidth(Line, LineHeight, LineWidth);
					if (LineWidth > Width)
					{
						Width = LineWidth;
					}
				}
			}
		}
		FCanvasTextItem TextItem(FVector2D::ZeroVector, Tasks[i].String, Font, FLinearColor(FColor::Black));
		Canvas.DrawItem(TextItem, vPosition);
		if (Tasks.IsValidIndex(i) && Tasks[i].bCompleted)
		{
			// struck through: across its middle (one line) or across it
			if (nLines == 1)
			{
				FCanvasLineItem LineItem(FVector2D::ZeroVector, FVector2D(Width + vPosition.X, Height * 0.5f + vPosition.Y));
				LineItem.LineThickness = 3.0f;
				LineItem.SetColor(FLinearColor(FColor::Black));
				Canvas.DrawItem(LineItem, FVector2D(vPosition.X, Height * 0.5f + vPosition.Y));
			}
			else
			{
				FCanvasLineItem LineItem(FVector2D::ZeroVector, FVector2D(Width + vPosition.X, Height + vPosition.Y));
				LineItem.LineThickness = 3.0f;
				LineItem.SetColor(FLinearColor(FColor::Black));
				Canvas.DrawItem(LineItem, FVector2D(vPosition.X, vPosition.Y));
			}
		}
		vPosition.Y += Height + 5.0f;
	}
	Canvas.Flush_GameThread();
}
