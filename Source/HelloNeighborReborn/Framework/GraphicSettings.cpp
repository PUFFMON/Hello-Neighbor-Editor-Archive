#include "HelloNeighborReborn.h"
#include "Framework/GraphicSettings.h"
#include "GameFramework/GameUserSettings.h"

UGraphicSettings::UGraphicSettings()
{
	m_pSettings = NULL;
	if (GEngine)
	{
		m_pSettings = GEngine->GetGameUserSettings();
	}
	if (m_pSettings)
	{
		m_pSettings->LoadSettings(false);
	}
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetAntiAliasingQuality() const
{
	return (EQualityGraphics)m_pSettings->GetAntiAliasingQuality();
}

FIntPoint UGraphicSettings::GetDesiredScreen() const
{
	// the resolution (the desktop's in windowed fullscreen) at the resolution quality
	FIntPoint Resolution = m_pSettings->GetScreenResolution();
	FIntPoint Desktop = m_pSettings->GetDesktopResolution();
	if (m_pSettings->GetFullscreenMode() == EWindowMode::WindowedFullscreen)
	{
		Resolution.X = Desktop.X;
	}
	if (m_pSettings->GetFullscreenMode() == EWindowMode::WindowedFullscreen)
	{
		Resolution.Y = Desktop.Y;
	}
	return FIntPoint((int32)m_pSettings->ScalabilityQuality.ResolutionQuality * Resolution.X / 100, Resolution.Y * (int32)m_pSettings->ScalabilityQuality.ResolutionQuality / 100);
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetEffectsQuality() const
{
	return (EQualityGraphics)m_pSettings->GetVisualEffectQuality();
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetPostProcessQuality() const
{
	return (EQualityGraphics)m_pSettings->GetPostProcessingQuality();
}

float UGraphicSettings::GetResolutionScale() const
{
	float CurrentScaleNormalized, CurrentScaleValue, MinScaleValue, MaxScaleValue;
	m_pSettings->GetResolutionScaleInformationEx(CurrentScaleNormalized, CurrentScaleValue, MinScaleValue, MaxScaleValue);
	return CurrentScaleNormalized;
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetShadowQuality() const
{
	return (EQualityGraphics)m_pSettings->GetShadowQuality();
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetTextureQuality() const
{
	return (EQualityGraphics)m_pSettings->GetTextureQuality();
}

TEnumAsByte<EQualityGraphics> UGraphicSettings::GetViewDistanceQuality() const
{
	return (EQualityGraphics)m_pSettings->GetViewDistanceQuality();
}

void UGraphicSettings::Save()
{
	m_pSettings->ApplySettings(false);
	m_pSettings->SaveSettings();
}

void UGraphicSettings::SetAntiAliasingQuality(EQualityGraphics Type)
{
	m_pSettings->SetAntiAliasingQuality(Type);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetEffectsQuality(EQualityGraphics Type)
{
	m_pSettings->SetVisualEffectQuality(Type);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetPostProcessQuality(EQualityGraphics Type)
{
	m_pSettings->SetPostProcessingQuality(Type);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetResolutionScale(float Scale)
{
	m_pSettings->SetResolutionScaleNormalized(Scale);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetShadowQuality(EQualityGraphics Type)
{
	m_pSettings->SetShadowQuality(Type);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetTextureQuality(EQualityGraphics Type)
{
	m_pSettings->SetTextureQuality(Type);
	m_pSettings->ApplySettings(false);
}

void UGraphicSettings::SetViewDistanceQuality(EQualityGraphics Type)
{
	m_pSettings->SetViewDistanceQuality(Type);
	m_pSettings->ApplySettings(false);
}
