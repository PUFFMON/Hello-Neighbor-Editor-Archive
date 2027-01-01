// ADoorBell: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "DoorBell.generated.h"

class UActionComponent;
class UStaticMeshComponent;

// A door bell: rings (Sound, the Neighbor hears it) when pressed while it has electricity
UCLASS()
class HELLONEIGHBORREBORN_API ADoorBell : public AElectric
{
	GENERATED_BODY()

public:
	ADoorBell();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

public:

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E0

public:

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4E8

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

};
