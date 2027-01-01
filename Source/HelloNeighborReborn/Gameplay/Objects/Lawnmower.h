#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lawnmower.generated.h"

class UActionComponent;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALawnmower : public AFlatActor
{
	GENERATED_BODY()

public:
	ALawnmower();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Knife;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound LoopSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound StartSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound EndSound;

	float m_fNoiseTimer;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnBeginInteract(AActor* pActor);
	void OnEndInteract(AActor* pActor);
};
