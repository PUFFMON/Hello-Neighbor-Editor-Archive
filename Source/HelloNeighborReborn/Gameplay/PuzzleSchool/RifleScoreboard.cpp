#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ARifleScoreboard::ARifleScoreboard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;
}

void ARifleScoreboard::BeginDestroy()
{
	AActor::BeginDestroy();
}

void ARifleScoreboard::BeginPlay()
{
	AElectric::BeginPlay();
	TextureRenderTarget2D = NewObject<UTextureRenderTarget2D>(this);
	TextureRenderTarget2D->ClearColor = FLinearColor::Black;
	TextureRenderTarget2D->InitAutoFormat(512, 512);
	TextureRenderTarget2D->UpdateResourceImmediate(true);
	DynamicMaterial = UMaterialInstanceDynamic::Create(StaticMeshComponent->GetMaterial(MaterialIndex), this);
	DynamicMaterial->SetTextureParameterValue(TEXT("Texture"), TextureRenderTarget2D);
	StaticMeshComponent->SetMaterial(MaterialIndex, DynamicMaterial);
	SetScore(0);
}

void ARifleScoreboard::Tick(float DeltaSeconds)
{
	AElectric::Tick(DeltaSeconds);
}

void ARifleScoreboard::SetScore(int32 Score)
{
	m_nScore = Score;
	if (TextureRenderTarget2D)
	{
		FCanvas Canvas(TextureRenderTarget2D->GameThread_GetRenderTargetResource(), NULL, 0.0f, 0.0f, 0.0f, GMaxRHIFeatureLevel);
		Canvas.Clear(FLinearColor::Black);
		if (ElectricComponent->IsElectricity())
		{
			FString Text = FString::FromInt(m_nScore);
			while (Text.Len() < 3)
			{
				Text = TEXT("0") + Text;
			}
			int32 Width, Height;
			Font->GetStringHeightAndWidth(Text, Height, Width);
			FCanvasTextItem TextItem(FVector2D(0.0f, 0.0f), FText::FromString(Text), Font, FLinearColor::White);
			Canvas.DrawItem(TextItem, FVector2D(246 - Width / 2, 266 - Height / 2));
		}
		Canvas.Flush_GameThread();
	}
}
