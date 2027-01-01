#pragma once

#include "GameFramework/Actor.h"
#include "Traps.generated.h"

class ABanana;
class ABucket;
class ACamera;
class AChair;
class AFlatActor;
class AMantrap;
class ATomato;

UCLASS()
class HELLONEIGHBORREBORN_API ATraps : public AActor
{
	GENERATED_BODY()

public:
	ATraps();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TArray<TSubclassOf<AFlatActor>> BarricadeClasses;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<AMantrap> MantrapClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<ABanana> BananaClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<ACamera> CameraClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<ABucket> BucketClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<AChair> ChairClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<ATomato> TomatoClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traps")
	bool bDebugKeyPoints;
};
