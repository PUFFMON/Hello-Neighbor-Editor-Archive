#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Electric.generated.h"

class UElectricComponent;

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

	virtual void ChangeConnection();

	void BlockElectricity(bool bBlock);
	AElectric* FindNotifier();
	AElectric* FindChanged();
	AElectric* FindBlocked();
	void Connect(AElectric* pElectric);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UElectricComponent* ElectricComponent;

	bool m_bByHuman;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool HasElectricity() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsGenerator() const;

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeConnection();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetGenerator(bool Generator);
};
