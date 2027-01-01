// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "ElectricComponent.generated.h"

class AElectric;

DECLARE_DELEGATE(FOnElectric);

UCLASS()
class HELLONEIGHBORREBORN_API UElectricComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UElectricComponent();

	virtual void BeginPlay() override;

	/** Is there a chain of switched-on parents up to a generator? Does not look at the switch of this item. */
	bool HasPower() const;

	/** Switched on and has power. */
	bool IsPowered() const;

	/** Tells this item and everything behind it whether there is power. */
	void Update();

	/** Like Update, but without the animated change. */
	void Restore();

	void Connect(AElectric* Parent);
	void Disconnect(AElectric* Parent);

	static UElectricComponent* Find(const AActor* Actor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent")
	TArray<AElectric*> ElectricParents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent")
	TArray<AElectric*> ElectricChilds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent")
	bool bGenerator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent")
	bool bLocalElectricity;

	// Set by the item that owns this component
	/** Power comes on while playing. If it is not set, OnSetOn is used. */
	FOnElectric OnTurnOn;
	/** Power goes off while playing. If it is not set, OnSetOff is used. */
	FOnElectric OnTurnOff;
	/** Switch to the powered state at once. */
	FOnElectric OnSetOn;
	/** Switch to the state without power at once. */
	FOnElectric OnSetOff;

	/** The value the item was placed with. */
	bool bDefaultLocalElectricity;
};
