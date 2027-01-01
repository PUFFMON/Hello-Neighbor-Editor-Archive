// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/TasksPaper.h"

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
	TextureRenderTarget2D->InitAutoFormat(512, 512);
	TextureRenderTarget2D->UpdateResourceImmediate(true);
	DynamicMaterial = UMaterialInstanceDynamic::Create(Material, this);
	if (DynamicMaterial)
	{
		DynamicMaterial->SetTextureParameterValue(TEXT("Texture"), TextureRenderTarget2D);
		StaticMeshComponent->SetMaterial(MaterialIndex, DynamicMaterial);
	}
}

void ATasksPaper::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!TextureRenderTarget2D || !Font)
	{
		return;
	}
	FCanvas Canvas(TextureRenderTarget2D->GameThread_GetRenderTargetResource(), nullptr, 0.0f, 0.0f, 0.0f, GMaxRHIFeatureLevel);
	Canvas.Clear(FLinearColor(FColor::White));
	if (BackTexture)
	{
		FCanvasTileItem tileItem(FVector2D::ZeroVector, BackTexture->Resource, FVector2D(12.0f, 12.0f), FLinearColor::White);
		Canvas.DrawItem(tileItem, FVector2D::ZeroVector);
	}
	FVector2D textPos(40.0f, 60.0f);
	for (const FPaperTask& Task : Tasks)
	{
		TArray<FString> Lines;
		const int32 linesCount = FMath::Max(1, Task.String.ToString().ParseIntoArray(Lines, TEXT("\n"), false));
		int32 h = 0;
		int32 w = 0;
		Font->GetStringHeightAndWidth(Task.String.ToString(), h, w);
		h = (h + 5) * linesCount - 5;
		if (linesCount > 1)
		{
			w = 0;
			for (const FString& Line : Lines)
			{
				int32 tmpH = 0;
				int32 tmpW = 0;
				Font->GetStringHeightAndWidth(Line, tmpH, tmpW);
				w = FMath::Max(w, tmpW);
			}
		}
		FCanvasTextItem txtItem(FVector2D::ZeroVector, Task.String, Font, FLinearColor(FColor::Black));
		Canvas.DrawItem(txtItem, textPos);
		if (Task.bCompleted)
		{
			// One line of text gets a line through its middle, more lines get a diagonal.
			const FVector2D Start(textPos.X, (linesCount == 1) ? textPos.Y + h * 0.5f : textPos.Y);
			const FVector2D End(textPos.X + w, (linesCount == 1) ? textPos.Y + h * 0.5f : textPos.Y + h);
			FCanvasLineItem lineItem(Start, End);
			lineItem.LineThickness = 3.0f;
			lineItem.SetColor(FLinearColor(FColor::Black));
			Canvas.DrawItem(lineItem);
		}
		textPos.Y += h + 5.0f;
	}
	Canvas.Flush_GameThread();
}
