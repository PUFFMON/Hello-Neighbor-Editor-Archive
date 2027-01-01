// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Volume.h"
#include "AmbienceVolume.generated.h"

class AActor;

UENUM(BlueprintType)
enum class EAmbienceType : uint8
{
	AT_HumanHouse,
	AT_SosedHouse,
};

UCLASS()
class HELLONEIGHBORREBORN_API AAmbienceVolume : public AVolume
{
	GENERATED_BODY()

public:
	AAmbienceVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AmbienceVolume")
	EAmbienceType Type;

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void SignOnBeginOverlap(AActor* OtherActor);

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void SignOnEndOverlap(AActor* OtherActor);
};
