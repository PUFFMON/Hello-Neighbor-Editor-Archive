// AFloors: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Floors.generated.h"

class AElevator;
class UActionComponent;
class UStaticMeshComponent;

// The floor panel of an elevator: placed on the elevator (its panel delta), its four buttons call it to a floor
UCLASS()
class HELLONEIGHBORREBORN_API AFloors : public AFlatActor
{
	GENERATED_BODY()

public:
	AFloors();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button1Component;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button2Component;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button3Component;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Button4Component;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElevator* Elevator;   // 0x4F8

private:
	// The button of a floor (0-3)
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

	// A button is pressed: the elevator (switched on and powered, stopped) goes to its floor
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
