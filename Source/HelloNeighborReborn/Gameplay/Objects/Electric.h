// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Electric.generated.h"

class ABulb;
class UElectricComponent;

UCLASS(abstract)
class HELLONEIGHBORREBORN_API AElectric : public AFlatActor
{
	GENERATED_BODY()

public:
	AElectric();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PostBeginPlay() override;
	virtual void RefreshGameData() override;
	bool FindChangeBulbs(TArray<ABulb*>& ListBulbs);
	AFlatActor* FindChangeActor() const;
	AFlatActor* FindHumanChangeActor() const;
	virtual void ChangeConnection();
	void ConnectTo(AElectric* pElectricActor);
	void DisconnectFrom(AElectric* pElectricActor);
	void BreakElectricity(bool bBreak);
	bool IsBreakElectricity() const;
	AElectric* GetBreakElectricityObject() const;
	void UpdateConnections();
	bool IsHumanChangeState() const { return m_bHumanChangeState; }

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeConnection"))
	void OnChangeConnection();

	UFUNCTION(BlueprintPure, Category = "Electric")
	bool IsGenerator() const;

	UFUNCTION(BlueprintCallable, Category = "Electric")
	void SetGenerator(bool Generator);

	UFUNCTION(BlueprintPure, Category = "Electric")
	bool HasElectricity() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Electric")
	UElectricComponent* ElectricComponent;


protected:
	bool m_bHumanChangeState;
};
