// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Weather.h"
#include "Framework/Util.h"
#include "HelloNeighborRebornGameMode.h"

#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/WindDirectionalSource.h"
#include "Atmosphere/AtmosphericFog.h"
#include "Atmosphere/AtmosphericFogComponent.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/WindDirectionalSourceComponent.h"

AWeather::AWeather()
{
	PrimaryActorTick.bCanEverTick = true;
	Number = 0;
	curIndex = -1;
	Lightings.SetNum(5);
	FLightingData& Data0 = Lightings[0];
	Data0.DirLightRotation = FRotator(167.0f, -18.0f, -27.0f);
	Data0.DirLightIntencity = 0.8f;
	Data0.DirLightColor = FColor(178, 199, 255);
	Data0.DirLightTemperature = 8000.0f;
	Data0.DirLightBloom = false;
	Data0.SkyLightIntencity = 2.0f;
	Data0.SkyLightColor = FColor(52, 17, 80);
	Data0.SkySphereBySunPosition = false;
	Data0.SkySphereSunBrightness = 5.0f;
	Data0.SkySphereCloudSpeed = 3.0f;
	Data0.SkySphereCloudOpacity = 0.5f;
	Data0.SkySphereStarsBrightness = 0.5f;
	Data0.SkySphereSunHeight = -1.0f;
	Data0.SkySphereHorizonFalloff = 20.0f;
	Data0.SkySphereZenitColor = FLinearColor(0.0f, 0.005f, 0.015f, 1.0f);
	Data0.SkySphereHorizonColor = FLinearColor(0.0f, 0.0f, 0.0f, 1.0f);
	Data0.SkySphereCloudColor = FLinearColor(0.9f, 0.9f, 1.0f, 1.0f);
	Data0.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Data0.AtmoSunMultiplier = 1.0f;
	Data0.AtmoFogMultiplier = 1.0f;
	Data0.AtmoDensityMultiplier = 1.0f;
	Data0.AtmoDensityOffset = 0.0f;
	Data0.AtmoDistanceScale = 1.0f;
	Data0.AtmoAltitudeScale = 1.0f;
	Data0.AtmoDistanceOffset = 0.0f;
	Data0.AtmoGroundOffset = -100000.0f;
	Data0.AtmoStartDistance = 15000.0f;
	Data0.AtmoSunDiscScale = 1.0f;
	Data0.AtmoDefaultBrightness = 50.0f;
	Data0.AtmoDefaultLightColor = FColor(255, 191, 193);
	Data0.WindStrength = 0.075221f;
	Data0.WindSpeed = 0.231565f;

	FLightingData& Data1 = Lightings[1];
	Data1.DirLightRotation = FRotator(130.0f, -12.0f, -158.0f);
	Data1.DirLightIntencity = 5.0f;
	Data1.DirLightColor = FColor(255, 187, 217);
	Data1.DirLightTemperature = 3906.0f;
	Data1.DirLightBloom = true;
	Data1.SkyLightIntencity = 7.0f;
	Data1.SkyLightColor = FColor(80, 67, 80);
	Data1.SkySphereBySunPosition = false;
	Data1.SkySphereSunBrightness = 22.0f;
	Data1.SkySphereCloudSpeed = 1.0f;
	Data1.SkySphereCloudOpacity = 1.4f;
	Data1.SkySphereStarsBrightness = 0.1f;
	Data1.SkySphereSunHeight = 0.13f;
	Data1.SkySphereHorizonFalloff = 3.5f;
	Data1.SkySphereZenitColor = FLinearColor(0.16f, 0.2f, 0.295f, 1.0f);
	Data1.SkySphereHorizonColor = FLinearColor(0.3f, 0.819f, 1.1f, 1.0f);
	Data1.SkySphereCloudColor = FLinearColor(0.675f, 0.38f, 0.485f, 1.0f);
	Data1.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Data1.AtmoSunMultiplier = 8.0f;
	Data1.AtmoFogMultiplier = 9.0f;
	Data1.AtmoDensityMultiplier = 1.0f;
	Data1.AtmoDensityOffset = 0.0f;
	Data1.AtmoDistanceScale = 2.81f;
	Data1.AtmoAltitudeScale = 1.661f;
	Data1.AtmoDistanceOffset = 0.742f;
	Data1.AtmoGroundOffset = -939330.0f;
	Data1.AtmoStartDistance = 1967.0f;
	Data1.AtmoSunDiscScale = 2.25f;
	Data1.AtmoDefaultBrightness = 1.64f;
	Data1.AtmoDefaultLightColor = FColor(255, 191, 193);
	Data1.WindStrength = 0.075221f;
	Data1.WindSpeed = 0.231565f;

	FLightingData& Data2 = Lightings[2];
	Data2.DirLightRotation = FRotator(149.0f, -59.0f, -98.0f);
	Data2.DirLightIntencity = 20.0f;
	Data2.DirLightColor = FColor(207, 226, 255);
	Data2.DirLightTemperature = 3857.0f;
	Data2.DirLightBloom = false;
	Data2.SkyLightIntencity = 5.0f;
	Data2.SkyLightColor = FColor(107, 47, 37);
	Data2.SkySphereBySunPosition = false;
	Data2.SkySphereSunBrightness = 11.0f;
	Data2.SkySphereCloudSpeed = 2.0f;
	Data2.SkySphereCloudOpacity = 1.4f;
	Data2.SkySphereStarsBrightness = 0.1f;
	Data2.SkySphereSunHeight = 0.65f;
	Data2.SkySphereHorizonFalloff = 3.5f;
	Data2.SkySphereZenitColor = FLinearColor(0.034f, 0.109f, 0.295f, 1.0f);
	Data2.SkySphereHorizonColor = FLinearColor(1.98f, 2.59f, 3.0f, 1.0f);
	Data2.SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
	Data2.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Data2.AtmoSunMultiplier = 0.605f;
	Data2.AtmoFogMultiplier = 0.5f;
	Data2.AtmoDensityMultiplier = 1.0f;
	Data2.AtmoDensityOffset = -1.0f;
	Data2.AtmoDistanceScale = 38.0f;
	Data2.AtmoAltitudeScale = 0.94f;
	Data2.AtmoDistanceOffset = -69535.5f;
	Data2.AtmoGroundOffset = -100000.0f;
	Data2.AtmoStartDistance = 939.8f;
	Data2.AtmoSunDiscScale = 1.0f;
	Data2.AtmoDefaultBrightness = 202.0f;
	Data2.AtmoDefaultLightColor = FColor(33, 113, 162);
	Data2.WindStrength = 0.075221f;
	Data2.WindSpeed = 0.231565f;

	FLightingData& Data3 = Lightings[3];
	Data3.DirLightRotation = FRotator(168.0f, -16.0f, -71.0f);
	Data3.DirLightIntencity = 5.5f;
	Data3.DirLightColor = FColor(255, 134, 87);
	Data3.DirLightTemperature = 4403.0f;
	Data3.DirLightBloom = true;
	Data3.SkyLightIntencity = 5.0f;
	Data3.SkyLightColor = FColor(15, 14, 71);
	Data3.SkySphereBySunPosition = false;
	Data3.SkySphereSunBrightness = 65.0f;
	Data3.SkySphereCloudSpeed = 2.0f;
	Data3.SkySphereCloudOpacity = 1.0f;
	Data3.SkySphereStarsBrightness = 0.0f;
	Data3.SkySphereSunHeight = 0.18f;
	Data3.SkySphereHorizonFalloff = 4.66f;
	Data3.SkySphereZenitColor = FLinearColor(0.295f, 0.22f, 0.258f, 1.0f);
	Data3.SkySphereHorizonColor = FLinearColor(3.0f, 0.83f, 0.0f, 1.0f);
	Data3.SkySphereCloudColor = FLinearColor(0.855f, 0.919f, 1.0f, 1.0f);
	Data3.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Data3.AtmoSunMultiplier = 0.3f;
	Data3.AtmoFogMultiplier = 1.5f;
	Data3.AtmoDensityMultiplier = 1.0f;
	Data3.AtmoDensityOffset = 0.0f;
	Data3.AtmoDistanceScale = 1.0f;
	Data3.AtmoAltitudeScale = 0.94f;
	Data3.AtmoDistanceOffset = 9.5f;
	Data3.AtmoGroundOffset = 100000.0f;
	Data3.AtmoStartDistance = 700.0f;
	Data3.AtmoSunDiscScale = 1.0f;
	Data3.AtmoDefaultBrightness = 25.0f;
	Data3.AtmoDefaultLightColor = FColor(255, 85, 0);
	Data3.WindStrength = 0.075221f;
	Data3.WindSpeed = 0.231565f;

	FLightingData& Data4 = Lightings[4];
	Data4.DirLightRotation = FRotator(143.5f, -42.0f, -74.0f);
	Data4.DirLightIntencity = 9.0f;
	Data4.DirLightColor = FColor(255, 195, 81);
	Data4.DirLightTemperature = 4403.0f;
	Data4.DirLightBloom = true;
	Data4.SkyLightIntencity = 3.0f;
	Data4.SkyLightColor = FColor(76, 0, 5);
	Data4.SkySphereBySunPosition = false;
	Data4.SkySphereSunBrightness = 50.0f;
	Data4.SkySphereCloudSpeed = 18.0f;
	Data4.SkySphereCloudOpacity = 5.0f;
	Data4.SkySphereStarsBrightness = 0.0f;
	Data4.SkySphereSunHeight = 0.47f;
	Data4.SkySphereHorizonFalloff = 3.0f;
	Data4.SkySphereZenitColor = FLinearColor(0.191f, 0.232f, 0.295f, 1.0f);
	Data4.SkySphereHorizonColor = FLinearColor(1.98f, 2.58f, 3.0f, 1.0f);
	Data4.SkySphereCloudColor = FLinearColor(0.215f, 0.203f, 0.151f, 1.0f);
	Data4.SkySphereOverallColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);
	Data4.AtmoSunMultiplier = 0.46f;
	Data4.AtmoFogMultiplier = 16.9f;
	Data4.AtmoDensityMultiplier = 0.001f;
	Data4.AtmoDensityOffset = 0.0f;
	Data4.AtmoDistanceScale = 1.0f;
	Data4.AtmoAltitudeScale = 1.0f;
	Data4.AtmoDistanceOffset = 57.5f;
	Data4.AtmoGroundOffset = -100000.0f;
	Data4.AtmoStartDistance = 1968.0f;
	Data4.AtmoSunDiscScale = 1.0f;
	Data4.AtmoDefaultBrightness = -17.0f;
	Data4.AtmoDefaultLightColor = FColor(195, 241, 255);
	Data4.WindStrength = 0.075221f;
	Data4.WindSpeed = 0.231565f;
}

void AWeather::BeginPlay()
{
	Super::BeginPlay();
	Number = -1;
	ApplyLighting(RandInt(4));
	if (AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode()))
	{
		pGameMode->OnRefreshDelegate.AddUObject(this, &AWeather::Refresh);
	}
}

void AWeather::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeather::Refresh()
{
	TArray<int32> Indexes;
	for (int32 i = 0; i < 4; ++i)
	{
		if (i != Number)
		{
			Indexes.Add(i);
		}
	}
	ApplyLighting(Indexes[FMath::Rand() % Indexes.Num()]);
}

// The sky sphere values of the lighting are not applied by the game's code.
void AWeather::ApplyLighting(int32 index)
{
	if (!Lightings.IsValidIndex(index))
	{
		return;
	}
	Number = index;
	const FLightingData& Data = Lightings[index];
	const bool bInit = IsActorInitialized();
	UWorld* pWorld = GetWorld();

	for (TObjectIterator<ADirectionalLight> it; it; ++it)
	{
		if (it->GetWorld() == pWorld && it->IsActorInitialized() == bInit)
		{
			it->SetActorRotation(Data.DirLightRotation);
			ULightComponent* pLight = it->GetLightComponent();
			pLight->SetIntensity(Data.DirLightIntencity);
			pLight->SetLightColor(FLinearColor(Data.DirLightColor), true);
			pLight->SetTemperature(Data.DirLightTemperature);
			pLight->SetEnableLightShaftBloom(Data.DirLightBloom);
		}
	}
	for (TObjectIterator<ASkyLight> it; it; ++it)
	{
		if (it->GetWorld() == pWorld && it->IsActorInitialized() == bInit)
		{
			it->GetLightComponent()->SetIntensity(Data.SkyLightIntencity);
			it->GetLightComponent()->SetLightColor(FLinearColor(Data.SkyLightColor));
		}
	}
	for (TObjectIterator<AAtmosphericFog> it; it; ++it)
	{
		if (it->GetWorld() == pWorld && it->IsActorInitialized() == bInit)
		{
			UAtmosphericFogComponent* pFog = it->GetAtmosphericFogComponent();
			pFog->SetSunMultiplier(Data.AtmoSunMultiplier);
			pFog->SetFogMultiplier(Data.AtmoFogMultiplier);
			pFog->SetDensityMultiplier(Data.AtmoDensityMultiplier);
			pFog->SetDensityOffset(Data.AtmoDensityOffset);
			pFog->SetDistanceScale(Data.AtmoDistanceScale);
			pFog->SetAltitudeScale(Data.AtmoAltitudeScale);
			pFog->SetDistanceOffset(Data.AtmoDistanceOffset);
			pFog->GroundOffset = Data.AtmoGroundOffset;
			pFog->SetStartDistance(Data.AtmoStartDistance);
			pFog->SunDiscScale = Data.AtmoSunDiscScale;
			pFog->SetDefaultBrightness(Data.AtmoDefaultBrightness);
			pFog->SetDefaultLightColor(FLinearColor(Data.AtmoDefaultLightColor));
		}
	}
	for (TObjectIterator<AWindDirectionalSource> it; it; ++it)
	{
		if (it->GetWorld() == pWorld && it->IsActorInitialized() == bInit)
		{
			it->GetComponent()->Strength = Data.WindStrength;
			it->GetComponent()->Speed = Data.WindSpeed;
		}
	}
}

#if WITH_EDITOR
void AWeather::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	Super::PostEditChangeProperty(e);
	if (e.Property && e.Property->GetName() == TEXT("Number"))
	{
		ApplyLighting(Number);
	}
}
#endif

AWeather* AWeather::FindWeather()
{
	for (TObjectIterator<AWeather> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			return *it;
		}
	}
	return nullptr;
}
