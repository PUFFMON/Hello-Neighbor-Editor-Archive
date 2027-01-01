// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "ElectricComponent.generated.h"

class AElectric;
class UProperty;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UElectricComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UElectricComponent();

	virtual void BeginPlay() override;
	bool IsElectricityExists();
	bool IsGlobalElectricityExists();
	void SetLocalElectricity(bool _localElectricity);
	void SetLocalElectricityNow(bool _localElectricity);
	void ConnectTo(AElectric* pElectricActor);
	void DisconnectFrom(AElectric* pElectricActor);
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif
	void SetGenerator(bool bGenerator);
	bool HasElectricity() const;
	void BreakElectricity(bool bBreak);
	bool IsBreakElectricity() const { return m_bBreakElectricity; }
	AElectric* GetBreakElectricityObject() const;
	void UpdateConnections();
	DECLARE_DELEGATE(FElecticEvent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent", meta = (DisplayName = "ConnectTo"))
	TArray<AElectric*> m_ConnectTo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent", meta = (DisplayName = "Links"))
	TArray<AElectric*> m_Links;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElectricComponent", meta = (DisplayName = "Generator"))
	bool m_bGenerator;

	bool bLocalElectricity;

protected:
	bool m_bHasElectricity;
	bool m_bBreakElectricity;
};
