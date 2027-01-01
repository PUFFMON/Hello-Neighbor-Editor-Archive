#include "HelloNeighborReborn.h"
#include "Gameplay/Weather.h"
#include "Atmosphere/AtmosphericFog.h"
#include "Atmosphere/AtmosphericFogComponent.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/WindDirectionalSourceComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/WindDirectionalSource.h"
#include "Framework/FlatStatics.h"
#include "HelloNeighborRebornGameMode.h"

AWeather::AWeather()
{
	PrimaryActorTick.bCanEverTick = true;
	// the 5 lightings (the first 4 are picked at random)
	Lightings.SetNum(5);
	Lightings[0].DirLightRotation = FRotator(167.0f, -18.0f, -27.0f);
	Lightings[0].DirLightIntencity = 0.8f;
	Lightings[0].DirLightColor = FColor(178, 199, 255, 255);
	Lightings[0].DirLightTemperature = 8000.0f;
	Lightings[0].DirLightBloom = false;
	Lightings[0].SkyLightIntencity = 2.0f;
	Lightings[0].SkyLightColor = FColor(52, 17, 80, 255);
	Lightings[0].SkySphereBySunPosition = false;
	Lightings[0].SkySphereSunBrightness = 5.0f;
	Lightings[0].SkySphereCloudSpeed = 3.0f;
	Lightings[0].SkySphereCloudOpacity = 0.5f;
	Lightings[0].SkySphereStarsBrightness = 0.5f;
	Lightings[0].SkySphereSunHeight = -1.0f;
	Lightings[0].SkySphereHorizonFalloff = 20.0f;
	Lightings[0].SkySphereZenitColor = FLinearColor(0.0f, 0.005f, 0.015f, 1.0f);
	Lightings[0].SkySphereHorizonColor = FLinearColor(0.0f, 0.0f, 0.0f, 1.0f);
	Lightings[0].SkySphereCloudColor = FLinearColor(0.9f, 0.9f, 1.0f, 1.0f);
	Lightings[0].SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Lightings[0].AtmoSunMultiplier = 1.0f;
	Lightings[0].AtmoFogMultiplier = 1.0f;
	Lightings[0].AtmoDensityMultiplier = 1.0f;
	Lightings[0].AtmoDensityOffset = 0.0f;
	Lightings[0].AtmoDistanceScale = 1.0f;
	Lightings[0].AtmoAltitudeScale = 1.0f;
	Lightings[0].AtmoDistanceOffset = 0.0f;
	Lightings[0].AtmoGroundOffset = -100000.0f;
	Lightings[0].AtmoStartDistance = 15000.0f;
	Lightings[0].AtmoSunDiscScale = 1.0f;
	Lightings[0].AtmoDefaultBrightness = 50.0f;
	Lightings[0].AtmoDefaultLightColor = FColor(255, 191, 193, 255);
	Lightings[0].WindStrength = 0.075221f;
	Lightings[0].WindSpeed = 0.231565f;
	Lightings[1].DirLightRotation = FRotator(130.0f, -12.0f, -158.0f);
	Lightings[1].DirLightIntencity = 5.0f;
	Lightings[1].DirLightColor = FColor(255, 187, 217, 255);
	Lightings[1].DirLightTemperature = 3906.0f;
	Lightings[1].DirLightBloom = true;
	Lightings[1].SkyLightIntencity = 7.0f;
	Lightings[1].SkyLightColor = FColor(80, 67, 80, 255);
	Lightings[1].SkySphereBySunPosition = false;
	Lightings[1].SkySphereSunBrightness = 22.0f;
	Lightings[1].SkySphereCloudSpeed = 1.0f;
	Lightings[1].SkySphereCloudOpacity = 1.4f;
	Lightings[1].SkySphereStarsBrightness = 0.1f;
	Lightings[1].SkySphereSunHeight = 0.13f;
	Lightings[1].SkySphereHorizonFalloff = 3.5f;
	Lightings[1].SkySphereZenitColor = FLinearColor(0.16f, 0.2f, 0.295f, 1.0f);
	Lightings[1].SkySphereHorizonColor = FLinearColor(0.3f, 0.819f, 1.1f, 1.0f);
	Lightings[1].SkySphereCloudColor = FLinearColor(0.675f, 0.38f, 0.485f, 1.0f);
	Lightings[1].SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Lightings[1].AtmoSunMultiplier = 8.0f;
	Lightings[1].AtmoFogMultiplier = 9.0f;
	Lightings[1].AtmoDensityMultiplier = 1.0f;
	Lightings[1].AtmoDensityOffset = 0.0f;
	Lightings[1].AtmoDistanceScale = 2.81f;
	Lightings[1].AtmoAltitudeScale = 1.661f;
	Lightings[1].AtmoDistanceOffset = 0.742f;
	Lightings[1].AtmoGroundOffset = -939330.0f;
	Lightings[1].AtmoStartDistance = 1967.0f;
	Lightings[1].AtmoSunDiscScale = 2.25f;
	Lightings[1].AtmoDefaultBrightness = 1.64f;
	Lightings[1].AtmoDefaultLightColor = FColor(255, 191, 193, 255);
	Lightings[1].WindStrength = 0.075221f;
	Lightings[1].WindSpeed = 0.231565f;
	Lightings[2].DirLightRotation = FRotator(149.0f, -59.0f, -98.0f);
	Lightings[2].DirLightIntencity = 20.0f;
	Lightings[2].DirLightColor = FColor(207, 226, 255, 255);
	Lightings[2].DirLightTemperature = 3857.0f;
	Lightings[2].DirLightBloom = false;
	Lightings[2].SkyLightIntencity = 5.0f;
	Lightings[2].SkyLightColor = FColor(107, 47, 37, 255);
	Lightings[2].SkySphereBySunPosition = false;
	Lightings[2].SkySphereSunBrightness = 11.0f;
	Lightings[2].SkySphereCloudSpeed = 2.0f;
	Lightings[2].SkySphereCloudOpacity = 1.4f;
	Lightings[2].SkySphereStarsBrightness = 0.1f;
	Lightings[2].SkySphereSunHeight = 0.65f;
	Lightings[2].SkySphereHorizonFalloff = 3.5f;
	Lightings[2].SkySphereZenitColor = FLinearColor(0.034f, 0.109f, 0.295f, 1.0f);
	Lightings[2].SkySphereHorizonColor = FLinearColor(1.98f, 2.59f, 3.0f, 1.0f);
	Lightings[2].SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
	Lightings[2].SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Lightings[2].AtmoSunMultiplier = 0.605f;
	Lightings[2].AtmoFogMultiplier = 0.5f;
	Lightings[2].AtmoDensityMultiplier = 1.0f;
	Lightings[2].AtmoDensityOffset = -1.0f;
	Lightings[2].AtmoDistanceScale = 38.0f;
	Lightings[2].AtmoAltitudeScale = 0.94f;
	Lightings[2].AtmoDistanceOffset = -69535.5f;
	Lightings[2].AtmoGroundOffset = -100000.0f;
	Lightings[2].AtmoStartDistance = 939.8f;
	Lightings[2].AtmoSunDiscScale = 1.0f;
	Lightings[2].AtmoDefaultBrightness = 202.0f;
	Lightings[2].AtmoDefaultLightColor = FColor(33, 113, 162, 255);
	Lightings[2].WindStrength = 0.075221f;
	Lightings[2].WindSpeed = 0.231565f;
	Lightings[3].DirLightRotation = FRotator(168.0f, -16.0f, -71.0f);
	Lightings[3].DirLightIntencity = 5.5f;
	Lightings[3].DirLightColor = FColor(255, 134, 87, 255);
	Lightings[3].DirLightTemperature = 4403.0f;
	Lightings[3].DirLightBloom = true;
	Lightings[3].SkyLightIntencity = 5.0f;
	Lightings[3].SkyLightColor = FColor(15, 14, 71, 255);
	Lightings[3].SkySphereBySunPosition = false;
	Lightings[3].SkySphereSunBrightness = 65.0f;
	Lightings[3].SkySphereCloudSpeed = 2.0f;
	Lightings[3].SkySphereCloudOpacity = 1.0f;
	Lightings[3].SkySphereStarsBrightness = 0.0f;
	Lightings[3].SkySphereSunHeight = 0.18f;
	Lightings[3].SkySphereHorizonFalloff = 4.66f;
	Lightings[3].SkySphereZenitColor = FLinearColor(0.295f, 0.22f, 0.258f, 1.0f);
	Lightings[3].SkySphereHorizonColor = FLinearColor(3.0f, 0.83f, 0.0f, 1.0f);
	Lightings[3].SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
	Lightings[3].SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Lightings[3].AtmoSunMultiplier = 0.3f;
	Lightings[3].AtmoFogMultiplier = 1.5f;
	Lightings[3].AtmoDensityMultiplier = 1.0f;
	Lightings[3].AtmoDensityOffset = 0.0f;
	Lightings[3].AtmoDistanceScale = 1.0f;
	Lightings[3].AtmoAltitudeScale = 0.94f;
	Lightings[3].AtmoDistanceOffset = 9.5f;
	Lightings[3].AtmoGroundOffset = 100000.0f;
	Lightings[3].AtmoStartDistance = 700.0f;
	Lightings[3].AtmoSunDiscScale = 1.0f;
	Lightings[3].AtmoDefaultBrightness = 25.0f;
	Lightings[3].AtmoDefaultLightColor = FColor(255, 85, 0, 255);
	Lightings[3].WindStrength = 0.075221f;
	Lightings[3].WindSpeed = 0.231565f;
	Lightings[4].DirLightRotation = FRotator(143.5f, -42.0f, -74.0f);
	Lightings[4].DirLightIntencity = 9.0f;
	Lightings[4].DirLightColor = FColor(255, 195, 81, 255);
	Lightings[4].DirLightTemperature = 4403.0f;
	Lightings[4].DirLightBloom = true;
	Lightings[4].SkyLightIntencity = 3.0f;
	Lightings[4].SkyLightColor = FColor(76, 0, 5, 255);
	Lightings[4].SkySphereBySunPosition = false;
	Lightings[4].SkySphereSunBrightness = 50.0f;
	Lightings[4].SkySphereCloudSpeed = 18.0f;
	Lightings[4].SkySphereCloudOpacity = 5.0f;
	Lightings[4].SkySphereStarsBrightness = 0.0f;
	Lightings[4].SkySphereSunHeight = 0.47f;
	Lightings[4].SkySphereHorizonFalloff = 3.0f;
	Lightings[4].SkySphereZenitColor = FLinearColor(0.191f, 0.232f, 0.295f, 1.0f);
	Lightings[4].SkySphereHorizonColor = FLinearColor(1.98f, 2.58f, 3.0f, 1.0f);
	Lightings[4].SkySphereCloudColor = FLinearColor(0.215f, 0.203f, 0.151f, 1.0f);
	Lightings[4].SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Lightings[4].AtmoSunMultiplier = 0.46f;
	Lightings[4].AtmoFogMultiplier = 16.9f;
	Lightings[4].AtmoDensityMultiplier = 0.001f;
	Lightings[4].AtmoDensityOffset = 0.0f;
	Lightings[4].AtmoDistanceScale = 1.0f;
	Lightings[4].AtmoAltitudeScale = 1.0f;
	Lightings[4].AtmoDistanceOffset = 57.5f;
	Lightings[4].AtmoGroundOffset = -100000.0f;
	Lightings[4].AtmoStartDistance = 1968.0f;
	Lightings[4].AtmoSunDiscScale = 1.0f;
	Lightings[4].AtmoDefaultBrightness = -17.0f;
	Lightings[4].AtmoDefaultLightColor = FColor(195, 241, 255, 255);
	Lightings[4].WindStrength = 0.075221f;
	Lightings[4].WindSpeed = 0.231565f;
}

void AWeather::BeginPlay()
{
	Super::BeginPlay();
	Number = -1;
	ApplyLighting(UFlatStatics::RandomInt(4));
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRestoreLevel.AddUObject(this, &AWeather::RestoreLevel);
	}
}

void AWeather::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

AWeather* AWeather::FindWeather()
{
	AWeather* pWeather = NULL;
	for (TGameObjectIterator<AWeather> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			pWeather = *It;
		}
	}
	return pWeather;
}

void AWeather::ApplyLighting(int32 Index)
{
	if (Index < 0 || Index >= Lightings.Num())
	{
		return;
	}
	Number = Index;
	FLightingData& Data = Lightings[Index];
	// the lights and effects of the level (in the game world, not the editor's: as initialized as the weather)
	bool bInitialized = IsActorInitialized();
	for (TGameObjectIterator<ADirectionalLight> It; It; ++It)
	{
		if (It->IsActorInitialized() == bInitialized)
		{
			// (the rotation's components are taken as yaw, roll, pitch)
			It->SetActorRotation(FRotator(Data.DirLightRotation.Yaw, Data.DirLightRotation.Roll, Data.DirLightRotation.Pitch));
			It->GetLightComponent()->SetIntensity(Data.DirLightIntencity);
			It->GetLightComponent()->SetLightColor(FLinearColor(Data.DirLightColor), true);
			It->GetLightComponent()->SetTemperature(Data.DirLightTemperature);
			It->GetLightComponent()->SetEnableLightShaftBloom(Data.DirLightBloom);
		}
	}
	for (TGameObjectIterator<ASkyLight> It; It; ++It)
	{
		if (It->IsActorInitialized() == bInitialized)
		{
			It->GetLightComponent()->SetIntensity(Data.SkyLightIntencity);
			It->GetLightComponent()->SetLightColor(FLinearColor(Data.SkyLightColor));
		}
	}
	for (TGameObjectIterator<AAtmosphericFog> It; It; ++It)
	{
		if (It->IsActorInitialized() == bInitialized)
		{
			It->GetAtmosphericFogComponent()->SetSunMultiplier(Data.AtmoSunMultiplier);
			It->GetAtmosphericFogComponent()->SetFogMultiplier(Data.AtmoFogMultiplier);
			It->GetAtmosphericFogComponent()->SetDensityMultiplier(Data.AtmoDensityMultiplier);
			It->GetAtmosphericFogComponent()->SetDensityOffset(Data.AtmoDensityOffset);
			It->GetAtmosphericFogComponent()->SetDistanceScale(Data.AtmoDistanceScale);
			It->GetAtmosphericFogComponent()->SetAltitudeScale(Data.AtmoAltitudeScale);
			It->GetAtmosphericFogComponent()->SetDistanceOffset(Data.AtmoDistanceOffset);
			It->GetAtmosphericFogComponent()->GroundOffset = Data.AtmoGroundOffset;
			It->GetAtmosphericFogComponent()->SetStartDistance(Data.AtmoStartDistance);
			It->GetAtmosphericFogComponent()->SunDiscScale = Data.AtmoSunDiscScale;
			It->GetAtmosphericFogComponent()->SetDefaultBrightness(Data.AtmoDefaultBrightness);
			It->GetAtmosphericFogComponent()->SetDefaultLightColor(FLinearColor(Data.AtmoDefaultLightColor));
		}
	}
	for (TGameObjectIterator<AWindDirectionalSource> It; It; ++It)
	{
		if (It->IsActorInitialized() == bInitialized)
		{
			It->GetComponent()->Strength = Data.WindStrength;
			It->GetComponent()->Speed = Data.WindSpeed;
		}
	}
}

void AWeather::RestoreLevel()
{
	// another of the first 4 lightings
	TArray<int32> Others;
	for (int32 i = 0; i < 4; i++)
	{
		if (i != Number)
		{
			Others.Add(i);
		}
	}
	ApplyLighting(Others[UFlatStatics::RandomInt(Others.Num())]);
}
