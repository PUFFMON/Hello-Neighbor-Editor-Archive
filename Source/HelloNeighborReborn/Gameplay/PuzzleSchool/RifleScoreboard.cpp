// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"
#include "CanvasItem.h"
#include "CanvasTypes.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ARifleScoreboard::ARifleScoreboard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;

	ElectricComponent->OnTurnOn.BindUObject(this, &ARifleScoreboard::Refresh);
	ElectricComponent->OnTurnOff.BindUObject(this, &ARifleScoreboard::Refresh);
}

void ARifleScoreboard::BeginPlay()
{
	Super::BeginPlay();

	TextureRenderTarget2D = NewObject<UTextureRenderTarget2D>(this);
	TextureRenderTarget2D->ClearColor = FLinearColor::Black;
	TextureRenderTarget2D->InitAutoFormat(512, 512);
	TextureRenderTarget2D->UpdateResourceImmediate(true);

	UMaterialInterface* Material = StaticMeshComponent->GetMaterial(MaterialIndex);
	DynamicMaterial = Material ? UMaterialInstanceDynamic::Create(Material, this) : nullptr;
	if (DynamicMaterial)
	{
		DynamicMaterial->SetTextureParameterValue(TEXT("Texture"), TextureRenderTarget2D);
		StaticMeshComponent->SetMaterial(MaterialIndex, DynamicMaterial);
	}
	SetScore(0);
}

void ARifleScoreboard::Refresh()
{
	SetScore(Score);
}

void ARifleScoreboard::SetScore(int32 NewScore)
{
	Score = NewScore;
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
	Canvas.Clear(FLinearColor::Black);
	if (Font && ElectricComponent->bLocalElectricity && ElectricComponent->HasPower())
	{
		const FString Text = FString::Printf(TEXT("%03d"), Score);
		int32 Height = 0;
		int32 Width = 0;
		Font->GetStringHeightAndWidth(Text, Height, Width);
		FCanvasTextItem TextItem(FVector2D(246 - Width / 2, 266 - Height / 2), FText::FromString(Text), Font, FLinearColor::White);
		Canvas.DrawItem(TextItem);
	}
	Canvas.Flush_GameThread();
}
