// AElectric: size 0x4E0 in the original build, class flags 0x20900081, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Electric.generated.h"

class UElectricComponent;

// An object of the electric network (generators, lights, devices)
UCLASS(Abstract)
class HELLONEIGHBORREBORN_API AElectric : public AFlatActor
{
	GENERATED_BODY()

public:
	AElectric();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;
	virtual void PostBeginPlay() override;

	// The connections changed: updates the electricity of this object and of everything it feeds
	virtual void ChangeConnection();

	// Cuts the electricity of this object (bBlock) or gives it back
	void BlockElectricity(bool bBlock);
	// The first object changed by the player found up the connections (depth first)
	AElectric* FindNotifier();
	// The first object found up the connections whose state changed (m_nChangeStates; depth first)
	AElectric* FindChanged();
	// The first object feeding this one directly that has its electricity cut (BlockElectricity)
	AElectric* FindBlocked();
	// Fed by another object (none: nothing)
	void Connect(AElectric* pElectric);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UElectricComponent* ElectricComponent;   // 0x4C8

	// The last change was made by the player: the Neighbor notices it (sounds he hears, ChangeState)
	bool m_bByHuman;   // 0x4D0

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool HasElectricity() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsGenerator() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeConnection();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetGenerator(bool Generator);   // flags 0x04020401, parms 0x1
};
