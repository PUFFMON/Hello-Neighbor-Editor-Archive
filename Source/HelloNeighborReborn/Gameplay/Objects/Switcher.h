// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "Switcher.generated.h"

class AActor;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASwitcher : public AElectric
{
	GENERATED_BODY()

public:
	ASwitcher();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	UStaticMeshComponent* PartComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FLocrot Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	float Time;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FSound OffSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FSound OnSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void On();
	void Off();
	void OnNow();
	void OffNow();
	bool IsOffed();
	bool IsOned();
	bool IsOffing();
	enum E_STATE
	{
		ES_ONED,
		ES_ONING,
		ES_OFFED,
		ES_OFFING,
	};

private:
	E_STATE state;
	FLocrot offTransform;
	float alpha;
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	void OnHit(AActor* pObject, const FVector& normalImpulse, const FHitResult& hit);
};
