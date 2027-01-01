// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Types.generated.h"

class USoundCue;

UENUM(BlueprintType)
enum class ESoundCategory : uint8
{
	FSC_Silent,
	FSC_Medium,
	FSC_Loud,
	FSC_Danger,
};

USTRUCT(BlueprintType)
struct FSound
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	ESoundCategory Category;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundCue* Sound;

	FSound()
	{
		Category = (ESoundCategory)0;
		Sound = nullptr;
	}
};

USTRUCT(BlueprintType)
struct FLocrot
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locrot")
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locrot")
	FRotator Rotation;

	FLocrot()
	{
		Location = FVector::ZeroVector;
		Rotation = FRotator::ZeroRotator;
	}
};
