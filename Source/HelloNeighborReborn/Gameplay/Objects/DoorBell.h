#pragma once

#include "Gameplay/Objects/Electric.h"
#include "DoorBell.generated.h"

class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoorBell : public AElectric
{
	GENERATED_BODY()

public:
	ADoorBell();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

public:

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

public:

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
