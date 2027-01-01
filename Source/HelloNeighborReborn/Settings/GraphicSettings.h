// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GraphicSettings.generated.h"

class UGameUserSettings;

UENUM(BlueprintType)
enum EQualityGraphics
{
	QG_LOW UMETA(DisplayName = "Low"),
	QG_MEDIUM UMETA(DisplayName = "Medium"),
	QG_HIGH UMETA(DisplayName = "High"),
	QG_ULTRA UMETA(DisplayName = "Ultra"),
};

// HACK
UCLASS()
class HELLONEIGHBORREBORN_API UTestGameUserSettings : public UObject
{
	GENERATED_BODY()

public:
	UTestGameUserSettings(const FObjectInitializer& ObjectInitializer);

	bool bUseVSync;
	Scalability::FQualityLevels ScalabilityQuality;
	uint32 ResolutionSizeX;
	uint32 ResolutionSizeY;
	uint32 LastUserConfirmedResolutionSizeX;
	uint32 LastUserConfirmedResolutionSizeY;
	int32 WindowPosX;
	int32 WindowPosY;
	int32 FullscreenMode;
	int32 LastConfirmedFullscreenMode;
	int32 PreferredFullscreenMode;
	uint32 Version;
	int32 AudioQualityLevel;
	float FrameRateLimit;
	float MinResolutionScale;
};

UCLASS()
class HELLONEIGHBORREBORN_API UGraphicSettings : public UObject
{
	GENERATED_BODY()

public:
	UGraphicSettings();

	// AntiAliasing
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetAntiAliasingQuality"))
	EQualityGraphics GetAntiAliasingQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetAntiAliasingQuality"))
	void SetAntiAliasingQuality(EQualityGraphics Type);

	// PostProcess
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetPostProcessQuality"))
	EQualityGraphics GetPostProcessQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetPostProcessQuality"))
	void SetPostProcessQuality(EQualityGraphics Type);

	// Shadow
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetShadowQuality"))
	EQualityGraphics GetShadowQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetShadowQuality"))
	void SetShadowQuality(EQualityGraphics Type);

	// Texture
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetTextureQuality"))
	EQualityGraphics GetTextureQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetTextureQuality"))
	void SetTextureQuality(EQualityGraphics Type);

	// Effects
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetEffectsQuality"))
	EQualityGraphics GetEffectsQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetEffectsQuality"))
	void SetEffectsQuality(EQualityGraphics Type);

	// ViewDistance
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetViewDistanceQuality"))
	EQualityGraphics GetViewDistanceQuality() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetViewDistanceQuality"))
	void SetViewDistanceQuality(EQualityGraphics Type);

	// ViewDistance
	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetResolutionScale"))
	float GetResolutionScale() const;

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings", meta = (DisplayName = "SetResolutionScale"))
	void SetResolutionScale(float Scale);

	UFUNCTION(BlueprintCallable, Category = "GraphicSettings")
	void Save();

	UFUNCTION(BlueprintPure, Category = "GraphicSettings", meta = (DisplayName = "GetDesiredScreen"))
	FIntPoint GetDesiredScreen() const;


private:
	bool GetPtrUserSettings();

	UGameUserSettings* m_pUserSettings;
};
