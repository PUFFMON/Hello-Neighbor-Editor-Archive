// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Music.generated.h"

class AHuman;
class ASosed;
class AWeather;
class UAudioComponent;
class USoundBase;
class USoundCue;

/** Where the player is, set by AAmbienceVolume. */
enum EMusicPlace
{
	MP_Street,
	MP_HumanHouse,
	MP_SosedHouse,
};

enum EMusicType
{
	MT_None,
	MT_Attack,
	MT_Idle,
	MT_Hunt,
	MT_House,
	MT_Night,
	MT_Morning,
	MT_Day,
	MT_Evening,

	/** Not changed until the sound is over. Nothing in Alpha 1 sets it. */
	MT_Once = 10,
	MT_Ending = 11,
};

enum EMusicFade
{
	MF_In,
	MF_Out,
	MF_None,
};

/** Picks the music: what the neighbour does comes first, then the house, then the time of day. */
UCLASS()
class HELLONEIGHBORREBORN_API AMusic : public AActor
{
	GENERATED_BODY()

public:
	AMusic();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Silence for the ending. */
	void StartEnding();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Day;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Night;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Morning;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Evening;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* House;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Attack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Hunt;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	USoundCue* Catch;

	EMusicPlace Place;
	EMusicType Type;
	EMusicFade Fade;
	ASosed* Sosed;
	AHuman* Human;

	/** Weather that the street music was picked for. */
	int32 LastWeather;
	AWeather* Weather;

	/** Comes when the old sound has faded out. */
	USoundBase* Pending;

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void SignOnAudioFinished();

private:
	void TickFade(float DeltaSeconds);
	bool IsSosedClose() const;

	/** Does nothing if it is playing already. */
	void Switch(EMusicType NewType, USoundBase* Sound, bool bInstant);
};
