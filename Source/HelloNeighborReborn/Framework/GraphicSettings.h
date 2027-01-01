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

	UGameUserSettings* m_pSettings;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetAntiAliasingQuality() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	FIntPoint GetDesiredScreen() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetEffectsQuality() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetPostProcessQuality() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	float GetResolutionScale() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetShadowQuality() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetTextureQuality() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EQualityGraphics> GetViewDistanceQuality() const;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Save();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetAntiAliasingQuality(EQualityGraphics Type);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetEffectsQuality(EQualityGraphics Type);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetPostProcessQuality(EQualityGraphics Type);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetResolutionScale(float Scale);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetShadowQuality(EQualityGraphics Type);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTextureQuality(EQualityGraphics Type);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetViewDistanceQuality(EQualityGraphics Type);
};
