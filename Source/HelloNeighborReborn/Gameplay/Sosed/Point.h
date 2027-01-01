// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Point.generated.h"

class UBillboardComponent;

UENUM(BlueprintType)
enum class EPointType : uint8
{
	PT_Empty UMETA(DisplayName = "Empty"),
	PT_Important UMETA(DisplayName = "Important"),
	PT_Barricade UMETA(DisplayName = "Barricade"),
	PT_SosedStart UMETA(DisplayName = "SosedStart"),
};

UCLASS()
class HELLONEIGHBORREBORN_API APoint : public AActor
{
	GENERATED_BODY()

public:
	APoint();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrapPoint")
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrapPoint")
	EPointType Type;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
