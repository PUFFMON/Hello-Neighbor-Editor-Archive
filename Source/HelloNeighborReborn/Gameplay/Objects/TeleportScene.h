// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Settings/RecoveryData.h"
#include "TeleportScene.generated.h"

class AActor;
class UBillboardComponent;
class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATeleportScene : public AFlatActor
{
	GENERATED_BODY()

public:
	ATeleportScene();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category = "TeleportScene", meta = (DisplayName = "GetNameScene"))
	const FName& GetNameScene() const { return NameScene; }

	UFUNCTION(BlueprintPure, Category = "TeleportScene", meta = (DisplayName = "GetPosSpawnPoint"))
	FVector GetPosSpawnPoint() const { return SpawnPoint->GetComponentLocation(); }


protected:
	// Call before load scene
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnLoadLevel"))
	void OnLoadLevel(const FName& Scene);

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeleportScene", meta = (DisplayName = "BoxComponent"))
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeleportScene", meta = (DisplayName = "SpawnPoint"))
	UBillboardComponent* SpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeleportScene", meta = (DisplayName = "NameScene"))
	FName NameScene;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeleportScene", meta = (DisplayName = "SaveParams"))
	FSaveParams SaveParams;
};
