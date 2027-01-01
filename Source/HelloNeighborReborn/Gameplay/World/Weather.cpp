// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/World/Weather.h"
#include "Atmosphere/AtmosphericFog.h"
#include "Atmosphere/AtmosphericFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/WindDirectionalSourceComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/WindDirectionalSource.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "HelloNeighborRebornGameMode.h"

AWeather::AWeather()
{
	PrimaryActorTick.bCanEverTick = true;

	// The values for the sky sphere are not used by the code, only by blueprints
	Lightings.SetNum(5);
	for (FLightingData& Data : Lightings)
	{
		Data.WindStrength = 0.075221f;
		Data.WindSpeed = 0.231565f;
	}

	{
		// Night
		FLightingData& Data = Lightings[0];
		Data.DirLightRotation = FRotator(167.0f, -18.0f, -27.0f);
		Data.DirLightIntencity = 0.8f;
		Data.DirLightColor = FColor(178, 199, 255);
		Data.DirLightTemperature = 8000.0f;
		Data.DirLightBloom = false;
		Data.SkyLightIntencity = 2.0f;
		Data.SkyLightColor = FColor(52, 17, 80);
		Data.SkySphereBySunPosition = false;
		Data.SkySphereSunBrightness = 5.0f;
		Data.SkySphereCloudSpeed = 3.0f;
		Data.SkySphereCloudOpacity = 0.5f;
		Data.SkySphereStarsBrightness = 0.5f;
		Data.SkySphereSunHeight = -1.0f;
		Data.SkySphereHorizonFalloff = 20.0f;
		Data.SkySphereZenitColor = FLinearColor(0.0f, 0.005f, 0.015f, 1.0f);
		Data.SkySphereHorizonColor = FLinearColor(0.0f, 0.0f, 0.0f, 1.0f);
		Data.SkySphereCloudColor = FLinearColor(0.9f, 0.9f, 1.0f, 1.0f);
		Data.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
		Data.AtmoSunMultiplier = 1.0f;
		Data.AtmoFogMultiplier = 1.0f;
		Data.AtmoDensityMultiplier = 1.0f;
		Data.AtmoDensityOffset = 0.0f;
		Data.AtmoDistanceScale = 1.0f;
		Data.AtmoAltitudeScale = 1.0f;
		Data.AtmoDistanceOffset = 0.0f;
		Data.AtmoGroundOffset = -100000.0f;
		Data.AtmoStartDistance = 15000.0f;
		Data.AtmoSunDiscScale = 1.0f;
		Data.AtmoDefaultBrightness = 50.0f;
		Data.AtmoDefaultLightColor = FColor(255, 191, 193);
	}

	{
		// Morning
		FLightingData& Data = Lightings[1];
		Data.DirLightRotation = FRotator(130.0f, -12.0f, -158.0f);
		Data.DirLightIntencity = 5.0f;
		Data.DirLightColor = FColor(255, 187, 217);
		Data.DirLightTemperature = 3906.0f;
		Data.DirLightBloom = true;
		Data.SkyLightIntencity = 7.0f;
		Data.SkyLightColor = FColor(80, 67, 80);
		Data.SkySphereBySunPosition = false;
		Data.SkySphereSunBrightness = 22.0f;
		Data.SkySphereCloudSpeed = 1.0f;
		Data.SkySphereCloudOpacity = 1.4f;
		Data.SkySphereStarsBrightness = 0.1f;
		Data.SkySphereSunHeight = 0.13f;
		Data.SkySphereHorizonFalloff = 3.5f;
		Data.SkySphereZenitColor = FLinearColor(0.16f, 0.2f, 0.295f, 1.0f);
		Data.SkySphereHorizonColor = FLinearColor(0.3f, 0.819f, 1.1f, 1.0f);
		Data.SkySphereCloudColor = FLinearColor(0.675f, 0.38f, 0.485f, 1.0f);
		Data.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
		Data.AtmoSunMultiplier = 8.0f;
		Data.AtmoFogMultiplier = 9.0f;
		Data.AtmoDensityMultiplier = 1.0f;
		Data.AtmoDensityOffset = 0.0f;
		Data.AtmoDistanceScale = 2.81f;
		Data.AtmoAltitudeScale = 1.661f;
		Data.AtmoDistanceOffset = 0.742f;
		Data.AtmoGroundOffset = -939330.0f;
		Data.AtmoStartDistance = 1967.0f;
		Data.AtmoSunDiscScale = 2.25f;
		Data.AtmoDefaultBrightness = 1.64f;
		Data.AtmoDefaultLightColor = FColor(255, 191, 193);
	}

	{
		// Day
		FLightingData& Data = Lightings[2];
		Data.DirLightRotation = FRotator(149.0f, -59.0f, -98.0f);
		Data.DirLightIntencity = 20.0f;
		Data.DirLightColor = FColor(207, 226, 255);
		Data.DirLightTemperature = 3857.0f;
		Data.DirLightBloom = false;
		Data.SkyLightIntencity = 5.0f;
		Data.SkyLightColor = FColor(107, 47, 37);
		Data.SkySphereBySunPosition = false;
		Data.SkySphereSunBrightness = 11.0f;
		Data.SkySphereCloudSpeed = 2.0f;
		Data.SkySphereCloudOpacity = 1.4f;
		Data.SkySphereStarsBrightness = 0.1f;
		Data.SkySphereSunHeight = 0.65f;
		Data.SkySphereHorizonFalloff = 3.5f;
		Data.SkySphereZenitColor = FLinearColor(0.034f, 0.109f, 0.295f, 1.0f);
		Data.SkySphereHorizonColor = FLinearColor(1.98f, 2.59f, 3.0f, 1.0f);
		Data.SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
		Data.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
		Data.AtmoSunMultiplier = 0.605f;
		Data.AtmoFogMultiplier = 0.5f;
		Data.AtmoDensityMultiplier = 1.0f;
		Data.AtmoDensityOffset = -1.0f;
		Data.AtmoDistanceScale = 38.0f;
		Data.AtmoAltitudeScale = 0.94f;
		Data.AtmoDistanceOffset = -69535.5f;
		Data.AtmoGroundOffset = -100000.0f;
		Data.AtmoStartDistance = 939.8f;
		Data.AtmoSunDiscScale = 1.0f;
		Data.AtmoDefaultBrightness = 202.0f;
		Data.AtmoDefaultLightColor = FColor(33, 113, 162);
	}

	{
		// Evening
		FLightingData& Data = Lightings[3];
		Data.DirLightRotation = FRotator(168.0f, -16.0f, -71.0f);
		Data.DirLightIntencity = 5.5f;
		Data.DirLightColor = FColor(255, 134, 87);
		Data.DirLightTemperature = 4403.0f;
		Data.DirLightBloom = true;
		Data.SkyLightIntencity = 5.0f;
		Data.SkyLightColor = FColor(15, 14, 71);
		Data.SkySphereBySunPosition = false;
		Data.SkySphereSunBrightness = 65.0f;
		Data.SkySphereCloudSpeed = 2.0f;
		Data.SkySphereCloudOpacity = 1.0f;
		Data.SkySphereStarsBrightness = 0.0f;
		Data.SkySphereSunHeight = 0.18f;
		Data.SkySphereHorizonFalloff = 4.66f;
		Data.SkySphereZenitColor = FLinearColor(0.295f, 0.22f, 0.258f, 1.0f);
		Data.SkySphereHorizonColor = FLinearColor(3.0f, 0.83f, 0.0f, 1.0f);
		Data.SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
		Data.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
		Data.AtmoSunMultiplier = 0.3f;
		Data.AtmoFogMultiplier = 1.5f;
		Data.AtmoDensityMultiplier = 1.0f;
		Data.AtmoDensityOffset = 0.0f;
		Data.AtmoDistanceScale = 1.0f;
		Data.AtmoAltitudeScale = 0.94f;
		Data.AtmoDistanceOffset = 9.5f;
		Data.AtmoGroundOffset = 100000.0f;
		Data.AtmoStartDistance = 700.0f;
		Data.AtmoSunDiscScale = 1.0f;
		Data.AtmoDefaultBrightness = 25.0f;
		Data.AtmoDefaultLightColor = FColor(255, 85, 0);
	}

	{
		// Red evening, never picked by itself
		FLightingData& Data = Lightings[4];
		Data.DirLightRotation = FRotator(143.5f, -42.0f, -74.0f);
		Data.DirLightIntencity = 9.0f;
		Data.DirLightColor = FColor(255, 195, 81);
		Data.DirLightTemperature = 4403.0f;
		Data.DirLightBloom = true;
		Data.SkyLightIntencity = 3.0f;
		Data.SkyLightColor = FColor(76, 0, 5);
		Data.SkySphereBySunPosition = false;
		Data.SkySphereSunBrightness = 50.0f;
		Data.SkySphereCloudSpeed = 18.0f;
		Data.SkySphereCloudOpacity = 5.0f;
		Data.SkySphereStarsBrightness = 0.0f;
		Data.SkySphereSunHeight = 0.47f;
		Data.SkySphereHorizonFalloff = 3.0f;
		Data.SkySphereZenitColor = FLinearColor(0.191f, 0.232f, 0.295f, 1.0f);
		Data.SkySphereHorizonColor = FLinearColor(1.98f, 2.58f, 3.0f, 1.0f);
		Data.SkySphereCloudColor = FLinearColor(0.215f, 0.203f, 0.151f, 1.0f);
		Data.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
		Data.AtmoSunMultiplier = 0.46f;
		Data.AtmoFogMultiplier = 16.9f;
		Data.AtmoDensityMultiplier = 0.001f;
		Data.AtmoDensityOffset = 0.0f;
		Data.AtmoDistanceScale = 1.0f;
		Data.AtmoAltitudeScale = 1.0f;
		Data.AtmoDistanceOffset = 57.5f;
		Data.AtmoGroundOffset = -100000.0f;
		Data.AtmoStartDistance = 1968.0f;
		Data.AtmoSunDiscScale = 1.0f;
		Data.AtmoDefaultBrightness = -17.0f;
		Data.AtmoDefaultLightColor = FColor(195, 241, 255);
	}
}

void AWeather::BeginPlay()
{
	Super::BeginPlay();
	Number = -1;
	Set(FMath::Rand() % 4);
	if (AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
	{
		GameMode->OnResetRound.AddUObject(this, &AWeather::ResetRound);
	}
}

void AWeather::ResetRound()
{
	TArray<int32> Others;
	for (int32 Index = 0; Index < 4; ++Index)
	{
		if (Index != Number)
		{
			Others.Add(Index);
		}
	}
	Set(Others[FMath::Rand() % Others.Num()]);
}

void AWeather::Set(int32 NewNumber)
{
	if (!Lightings.IsValidIndex(NewNumber))
	{
		return;
	}
	Number = NewNumber;
	const FLightingData& Data = Lightings[Number];

	// Only lights that run at the same time as the weather. Otherwise the level in the editor would change too.
	for (TObjectIterator<AActor> It; It; ++It)
	{
		if (It->IsActorInitialized() != IsActorInitialized() || It->IsPendingKill() || It->GetWorld() != GetWorld())
		{
			continue;
		}

		if (ADirectionalLight* Light = Cast<ADirectionalLight>(*It))
		{
			// The three numbers were typed in the order of the editor: roll, pitch, yaw
			const FRotator& Rotation = Data.DirLightRotation;
			Light->SetActorRotation(FRotator(Rotation.Yaw, Rotation.Roll, Rotation.Pitch));
			ULightComponent* Component = Light->GetLightComponent();
			Component->SetIntensity(Data.DirLightIntencity);
			Component->SetLightColor(FLinearColor(Data.DirLightColor));
			Component->SetTemperature(Data.DirLightTemperature);
			Component->SetEnableLightShaftBloom(Data.DirLightBloom);
		}
		else if (ASkyLight* SkyLight = Cast<ASkyLight>(*It))
		{
			SkyLight->GetLightComponent()->SetIntensity(Data.SkyLightIntencity);
			SkyLight->GetLightComponent()->SetLightColor(FLinearColor(Data.SkyLightColor));
		}
		else if (AAtmosphericFog* Fog = Cast<AAtmosphericFog>(*It))
		{
			UAtmosphericFogComponent* Component = Fog->GetAtmosphericFogComponent();
			Component->SetSunMultiplier(Data.AtmoSunMultiplier);
			Component->SetFogMultiplier(Data.AtmoFogMultiplier);
			Component->SetDensityMultiplier(Data.AtmoDensityMultiplier);
			Component->SetDensityOffset(Data.AtmoDensityOffset);
			Component->SetDistanceScale(Data.AtmoDistanceScale);
			Component->SetAltitudeScale(Data.AtmoAltitudeScale);
			Component->SetDistanceOffset(Data.AtmoDistanceOffset);
			Component->GroundOffset = Data.AtmoGroundOffset;
			Component->SetStartDistance(Data.AtmoStartDistance);
			Component->SunDiscScale = Data.AtmoSunDiscScale;
			Component->SetDefaultBrightness(Data.AtmoDefaultBrightness);
			Component->SetDefaultLightColor(FLinearColor(Data.AtmoDefaultLightColor));
		}
		else if (AWindDirectionalSource* Wind = Cast<AWindDirectionalSource>(*It))
		{
			Wind->GetComponent()->Strength = Data.WindStrength;
			Wind->GetComponent()->Speed = Data.WindSpeed;
		}
	}
}
