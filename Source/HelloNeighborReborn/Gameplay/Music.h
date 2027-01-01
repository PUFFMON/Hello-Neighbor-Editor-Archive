#pragma once

#include "HNTypes.h"
#include "Music.generated.h"

class AHuman;
class ASosed;
class AWeather;
class UAudioComponent;
class USoundBase;
class USoundCue;

enum class EMusicAmbience : int32
{
	Outside,
	HumanHouse,
	SosedHouse,
};

UCLASS()
class HELLONEIGHBORREBORN_API AMusic : public AActor
{
	GENERATED_BODY()

public:
	AMusic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Street;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* House;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Catch;

	EMusicAmbience m_eAmbience;
	int32 m_nTrack;
	int32 m_nFade;
	ASosed* m_pSosed;
	AHuman* m_pHuman;
	int32 m_nLighting;
	AWeather* m_pWeather;
	USoundBase* m_pNextSound;

private:
	void UpdateSound(USoundBase* NewSound, bool bImmediately);
	USoundBase* GetTargetSound() const
	{
		if (m_nFade == 0 || m_nFade == 2)
		{
			return AudioComponent->Sound;
		}
		return m_pNextSound;
	}

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static AMusic* FindMusic();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTargetMusic(USoundCue* pTargetMusic, bool silent);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SignOnAudioFinished();
};
