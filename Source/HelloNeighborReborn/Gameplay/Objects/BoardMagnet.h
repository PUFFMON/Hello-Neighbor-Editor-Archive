// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "BoardMagnet.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABoardMagnet : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoardMagnet();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BoardMagnet")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BoardMagnet")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BoardMagnet")
	FString Key;
};
