// ALawnmower: size 0x550 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lawnmower.generated.h"

class UActionComponent;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

// A lawnmower: switched on (used) it rolls forward on the ground while upright, its wheels and knife turn, and the
// Neighbor hears it twice a second
UCLASS()
class HELLONEIGHBORREBORN_API ALawnmower : public AFlatActor
{
	GENERATED_BODY()

public:
	ALawnmower();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel1;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel2;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel3;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Wheel4;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Knife;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound LoopSound;   // 0x510

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound StartSound;   // 0x520

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound EndSound;   // 0x530

	float m_fNoiseTimer;   // 0x540

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnBeginInteract(AActor* pActor);
	void OnEndInteract(AActor* pActor);

};
