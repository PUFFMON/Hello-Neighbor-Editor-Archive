// UGraphicSettings: size 0x38 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "HNTypes.h"
#include "GraphicSettings.generated.h"

class UGameUserSettings;

UCLASS()
class HELLONEIGHBORREBORN_API UGraphicSettings : public UObject
{
	GENERATED_BODY()

public:
	UGraphicSettings();

	// The engine's game user settings (loaded at construction)
	UGameUserSettings* m_pSettings;   // 0x30


public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetAntiAliasingQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	FIntPoint GetDesiredScreen() const;   // flags 0x54820401, parms 0x8

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetEffectsQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetPostProcessQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	float GetResolutionScale() const;   // flags 0x54020401, parms 0x4

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetShadowQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetTextureQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetViewDistanceQuality() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Save();   // flags 0x04020401, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetAntiAliasingQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetEffectsQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetPostProcessQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetResolutionScale(float Scale);   // flags 0x04020401, parms 0x4

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetShadowQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTextureQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetViewDistanceQuality(EQualityGraphics Type);   // flags 0x04020401, parms 0x1
};
