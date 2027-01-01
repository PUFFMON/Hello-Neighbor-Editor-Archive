// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Floors.generated.h"

class AActor;
class AElevator;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFloors : public AFlatActor
{
	GENERATED_BODY()

public:
	AFloors();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	UStaticMeshComponent* Button1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	UStaticMeshComponent* Button2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	UStaticMeshComponent* Button3Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	UStaticMeshComponent* Button4Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floor")
	AElevator* Elevator;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UStaticMeshComponent* GetButtonComponent(int32 index);

	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
