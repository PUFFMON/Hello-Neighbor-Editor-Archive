// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Music.generated.h"

class AHuman;
class ASosed;
class AWeather;
class UAudioComponent;
class USoundBase;
class USoundCue;

UCLASS()
class HELLONEIGHBORREBORN_API AMusic : public AActor
{
	GENERATED_BODY()

public:
	AMusic();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Street;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* House;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Catch;

	UFUNCTION(BlueprintCallable, Category = "Music")
	void SignOnAudioFinished();

	UFUNCTION(BlueprintCallable, Category = "Music")
	void SetTargetMusic(USoundCue* pTargetMusic, bool silent = false);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void OnCatch();

	UFUNCTION(BlueprintCallable, Category = "Music")
	static AMusic* FindMusic();

	enum E_HUMAN_STATE
	{
		EHS_STREET,
		EHS_HUMAN_HOUSE,
		EHS_SOSED_HOUSE,
	};

private:
	E_HUMAN_STATE humanState;

public:
	enum E_CHANNEL_STATE
	{
		ECS_SILENT,
		ECS_HOUSE,
		ECS_STREET,
		ESC_CATCH,
		ESC_TARGET,
	};

private:
	E_CHANNEL_STATE channelState;

public:
	enum E_SWITCH_STATE
	{
		ESS_VOLUME_UP,
		ESS_VOLUME_DOWN,
		ESS_DONE,
	};

private:
	E_SWITCH_STATE switchState;
	ASosed* pSosed;
	AHuman* pHuman;
	int32 lastLighting;
	AWeather* pWeather;

	USoundCue* pNextSound;

	USoundBase* GetPotencialMusic();

	void WantMusic(USoundCue* pSound, bool immediately);
};
