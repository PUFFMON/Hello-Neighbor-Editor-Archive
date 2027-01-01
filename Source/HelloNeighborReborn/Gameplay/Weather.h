// AWeather: size 0x3A0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Weather.generated.h"

// The weather of the level: one of its lightings (the directional lights, sky lights, atmospheric fogs and wind sources
// of the level set to it), at random at the start and another one at each level restore
UCLASS()
class HELLONEIGHBORREBORN_API AWeather : public AActor
{
	GENERATED_BODY()

public:
	AWeather();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// The weather of the level (the last initialized one)
	static AWeather* FindWeather();
	// Sets the level to a lighting (Number)
	void ApplyLighting(int32 Index);
	// Bound to the game mode's level restore: another of the first 4 lightings at random
	void RestoreLevel();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FLightingData> Lightings;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Number;   // 0x398

};
