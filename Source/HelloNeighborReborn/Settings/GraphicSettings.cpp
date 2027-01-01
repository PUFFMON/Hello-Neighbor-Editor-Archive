// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Settings/GraphicSettings.h"

#include "GameFramework/GameUserSettings.h"

UTestGameUserSettings::UTestGameUserSettings(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

UGraphicSettings::UGraphicSettings()
{
	m_pUserSettings = nullptr;
	if (!HasAnyFlags(RF_ClassDefaultObject) && GetPtrUserSettings())
	{
		// MinResolutionScale is protected in the engine class
		UTestGameUserSettings* pSettings = reinterpret_cast<UTestGameUserSettings*>(m_pUserSettings);
		if (pSettings->MinResolutionScale > 100.0f)
		{
			pSettings->MinResolutionScale = 10.0f;
		}
		m_pUserSettings->SetResolutionScaleNormalized(1.0f);
		m_pUserSettings->LoadSettings(false);
	}
}

bool UGraphicSettings::GetPtrUserSettings()
{
	if (!m_pUserSettings && GEngine)
	{
		m_pUserSettings = GEngine->GetGameUserSettings();
	}
	return m_pUserSettings != nullptr;
}

EQualityGraphics UGraphicSettings::GetAntiAliasingQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetAntiAliasingQuality() : QG_LOW;
}

void UGraphicSettings::SetAntiAliasingQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetAntiAliasingQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

EQualityGraphics UGraphicSettings::GetPostProcessQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetPostProcessingQuality() : QG_LOW;
}

void UGraphicSettings::SetPostProcessQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetPostProcessingQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

EQualityGraphics UGraphicSettings::GetShadowQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetShadowQuality() : QG_LOW;
}

void UGraphicSettings::SetShadowQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetShadowQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

EQualityGraphics UGraphicSettings::GetTextureQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetTextureQuality() : QG_LOW;
}

void UGraphicSettings::SetTextureQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetTextureQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

EQualityGraphics UGraphicSettings::GetEffectsQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetVisualEffectQuality() : QG_LOW;
}

void UGraphicSettings::SetEffectsQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetVisualEffectQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

EQualityGraphics UGraphicSettings::GetViewDistanceQuality() const
{
	return m_pUserSettings ? (EQualityGraphics)m_pUserSettings->GetViewDistanceQuality() : QG_LOW;
}

void UGraphicSettings::SetViewDistanceQuality(EQualityGraphics Type)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetViewDistanceQuality(Type);
		m_pUserSettings->ApplySettings(false);
	}
}

float UGraphicSettings::GetResolutionScale() const
{
	float Normalized = 1.0f;
	float Value = 0.0f;
	float MinValue = 0.0f;
	float MaxValue = 0.0f;
	if (m_pUserSettings)
	{
		m_pUserSettings->GetResolutionScaleInformationEx(Normalized, Value, MinValue, MaxValue);
	}
	return Normalized;
}

void UGraphicSettings::SetResolutionScale(float Scale)
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->SetResolutionScaleNormalized(Scale);
		m_pUserSettings->ApplySettings(false);
	}
}

void UGraphicSettings::Save()
{
	if (GetPtrUserSettings())
	{
		m_pUserSettings->ApplySettings(false);
		m_pUserSettings->SaveSettings();
	}
}

FIntPoint UGraphicSettings::GetDesiredScreen() const
{
	if (!m_pUserSettings)
	{
		return FIntPoint::ZeroValue;
	}
	const FIntPoint Screen = m_pUserSettings->GetScreenResolution();
	const FIntPoint Desktop = m_pUserSettings->GetDesktopResolution();
	const FIntPoint Size = m_pUserSettings->GetFullscreenMode() == EWindowMode::WindowedFullscreen ? Desktop : Screen;
	const int32 Scale = (int32)m_pUserSettings->ScalabilityQuality.ResolutionQuality;
	return FIntPoint(Size.X * Scale / 100, Size.Y * Scale / 100);
}
