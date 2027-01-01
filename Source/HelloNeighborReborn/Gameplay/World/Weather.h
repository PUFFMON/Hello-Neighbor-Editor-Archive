// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Weather.generated.h"

USTRUCT(BlueprintType)
struct FLightingData
{
	GENERATED_USTRUCT_BODY()

	/** In the order roll, pitch, yaw; see AWeather::Set. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FRotator DirLightRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float DirLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FColor DirLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float DirLightTemperature;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	bool DirLightBloom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkyLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FColor SkyLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	bool SkySphereBySunPosition;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereSunBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereCloudSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereCloudOpacity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereStarsBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereSunHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float SkySphereHorizonFalloff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FLinearColor SkySphereZenitColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FLinearColor SkySphereHorizonColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FLinearColor SkySphereCloudColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FLinearColor SkySphereOverallColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoSunMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoFogMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoDensityMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoDensityOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoDistanceScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoAltitudeScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoDistanceOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoGroundOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoStartDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoSunDiscScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float AtmoDefaultBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	FColor AtmoDefaultLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float WindStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightingData")
	float WindSpeed;

	FLightingData()
	{
		DirLightRotation = FRotator::ZeroRotator;
		DirLightIntencity = 0.0f;
		DirLightColor = FColor(0, 0, 0, 0);
		DirLightTemperature = 0.0f;
		DirLightBloom = false;
		SkyLightIntencity = 0.0f;
		SkyLightColor = FColor(0, 0, 0, 0);
		SkySphereBySunPosition = false;
		SkySphereSunBrightness = 0.0f;
		SkySphereCloudSpeed = 0.0f;
		SkySphereCloudOpacity = 0.0f;
		SkySphereStarsBrightness = 0.0f;
		SkySphereSunHeight = 0.0f;
		SkySphereHorizonFalloff = 0.0f;
		SkySphereZenitColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
		SkySphereHorizonColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
		SkySphereCloudColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
		SkySphereOverallColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
		AtmoSunMultiplier = 0.0f;
		AtmoFogMultiplier = 0.0f;
		AtmoDensityMultiplier = 0.0f;
		AtmoDensityOffset = 0.0f;
		AtmoDistanceScale = 0.0f;
		AtmoAltitudeScale = 0.0f;
		AtmoDistanceOffset = 0.0f;
		AtmoGroundOffset = 0.0f;
		AtmoStartDistance = 0.0f;
		AtmoSunDiscScale = 0.0f;
		AtmoDefaultBrightness = 0.0f;
		AtmoDefaultLightColor = FColor(0, 0, 0, 0);
		WindStrength = 0.0f;
		WindSpeed = 0.0f;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API AWeather : public AActor
{
	GENERATED_BODY()

public:
	AWeather();
	virtual void BeginPlay() override;

	/** Night, morning, day, evening; number 4 is never picked by itself. */
	void Set(int32 NewNumber);

	/** Another one of the first four. Bound to AHelloNeighborRebornGameMode::OnResetRound. */
	void ResetRound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	TArray<FLightingData> Lightings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	int32 Number;
};
