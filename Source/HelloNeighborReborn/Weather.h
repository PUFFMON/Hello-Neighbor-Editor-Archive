// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Weather.generated.h"

USTRUCT()
struct FLightingData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FRotator DirLightRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float DirLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FColor DirLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float DirLightTemperature;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	bool DirLightBloom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkyLightIntencity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FColor SkyLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	bool SkySphereBySunPosition;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereSunBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereCloudSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereCloudOpacity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereStarsBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereSunHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float SkySphereHorizonFalloff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FLinearColor SkySphereZenitColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FLinearColor SkySphereHorizonColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FLinearColor SkySphereCloudColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FLinearColor SkySphereOverallColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoSunMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoFogMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoDensityMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoDensityOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoDistanceScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoAltitudeScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoDistanceOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoGroundOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoStartDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoSunDiscScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float AtmoDefaultBrightness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	FColor AtmoDefaultLightColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float WindStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lighting")
	float WindSpeed;

};

UCLASS()
class HELLONEIGHBORREBORN_API AWeather : public AActor
{
	GENERATED_BODY()

public:
	AWeather();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	TArray<FLightingData> Lightings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	int32 Number;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void ApplyLighting(int32 index);
	void Refresh();
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif
	static AWeather* FindWeather();

private:
	int32 curIndex;
};
