// AMusic: size 0x3E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Music.generated.h"

class AHuman;
class ASosed;
class AWeather;
class UAudioComponent;
class USoundBase;
class USoundCue;

// Where the player is, for the music
enum class EMusicAmbience : int32
{
	Outside,
	HumanHouse,
	SosedHouse,
};

// The background music, attached to the player: the street's outside, the house's in the Neighbor's rooms, none in
// the player's house; a change fades the playing music out and the new one in. A target music (SetTargetMusic) or
// the catch music stays until changed from outside.
UCLASS()
class HELLONEIGHBORREBORN_API AMusic : public AActor
{
	GENERATED_BODY()

public:
	AMusic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Street;   // 0x390

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* House;   // 0x398

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Catch;   // 0x3A0

	EMusicAmbience m_eAmbience;   // 0x3A8
	// What plays: 0 nothing, 1 house, 2 street, 3 catch, 4 a target music (3 and 4 are kept until changed)
	int32 m_nTrack;   // 0x3AC
	// 0 fading in, 1 fading out (to m_pNextSound), 2 steady
	int32 m_nFade;   // 0x3B0
	ASosed* m_pSosed;   // 0x3B8
	AHuman* m_pHuman;   // 0x3C0
	// The weather's lighting the music was chosen for (not used by this version)
	int32 m_nLighting;   // 0x3C8
	AWeather* m_pWeather;   // 0x3D0
	USoundBase* m_pNextSound;   // 0x3D8

private:
	// Changes the music: at once (bImmediately), otherwise the playing one fades out first (or the new one fades in)
	void UpdateSound(USoundBase* NewSound, bool bImmediately);
	// The music playing, or the one coming after the fade out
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
	static AMusic* FindMusic();   // flags 0x04022401, parms 0x8

public:
	// Plays a music at once until the next target music (none: silence when silent, otherwise the music of the place)
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTargetMusic(USoundCue* pTargetMusic, bool silent);   // flags 0x04020401, parms 0x10

public:
	// The catch music has ended
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SignOnAudioFinished();   // flags 0x04020401, parms 0x0
};
