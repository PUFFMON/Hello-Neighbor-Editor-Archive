#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Floors.generated.h"

class AElevator;
class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFloors : public AFlatActor
{
	GENERATED_BODY()

public:
	AFloors();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button3Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button4Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElevator* Elevator;

private:
	UStaticMeshComponent* GetButton(int32 Index)
	{
		if (Index == 0)
		{
			return Button1Component;
		}
		if (Index == 1)
		{
			return Button2Component;
		}
		if (Index == 2)
		{
			return Button3Component;
		}
		return Button4Component;
	}

	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
