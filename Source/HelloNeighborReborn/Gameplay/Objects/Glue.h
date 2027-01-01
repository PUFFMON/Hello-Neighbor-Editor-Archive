// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Glue.generated.h"

class ACharacter;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EGlueState : uint8
{
	GS_DRY UMETA(DisplayName = "Dry"),
	GS_SCALED UMETA(DisplayName = "Scaled"),
	GS_DESTROY UMETA(DisplayName = "Destroy"),
};

UCLASS()
class HELLONEIGHBORREBORN_API AGlue : public AFlatActor
{
	GENERATED_BODY()

public:
	AGlue();

	UFUNCTION(BlueprintPure, Category = "Glue", meta = (DisplayName = "GetGlueState"))
	EGlueState GetGlueState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Glue", meta = (DisplayName = "SetGlueState"))
	void SetGlueState(EGlueState State);

	UFUNCTION(BlueprintCallable, Category = "Glue", meta = (DisplayName = "BeginOverlapCharacter"))
	void BeginOverlapCharacter(ACharacter* Character) const;

	UFUNCTION(BlueprintCallable, Category = "Glue", meta = (DisplayName = "EndOverlapCharacter"))
	void EndOverlapCharacter(ACharacter* Character) const;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Glue", meta = (DisplayName = "StaticMeshComponent"))
	UStaticMeshComponent* StaticMeshComponent;


private:
	EGlueState m_eState;
};
