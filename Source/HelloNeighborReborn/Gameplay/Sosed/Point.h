// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Point.generated.h"

class UBillboardComponent;

UENUM(BlueprintType)
enum class EPointType : uint8
{
	PT_Empty,
	PT_Important,
	PT_Barricade,
	PT_Room,
	PT_Ambush,
	PT_SosedStart,
};

UCLASS()
class HELLONEIGHBORREBORN_API APoint : public AActor
{
	GENERATED_BODY()

public:
	APoint();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Point")
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Point")
	EPointType Type;
};
