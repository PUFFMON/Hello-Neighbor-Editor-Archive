#pragma once

#include "HNTypes.h"
#include "Weather.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API AWeather : public AActor
{
	GENERATED_BODY()

public:
	AWeather();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	static AWeather* FindWeather();
	void ApplyLighting(int32 Index);
	void RestoreLevel();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FLightingData> Lightings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Number;
};
