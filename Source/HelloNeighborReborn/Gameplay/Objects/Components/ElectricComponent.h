// UElectricComponent: size 0xF8 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "ElectricComponent.generated.h"

class AElectric;

// The electric connections of an object: a generator has electricity, anything else gets it from what it connects to
UCLASS()
class HELLONEIGHBORREBORN_API UElectricComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UElectricComponent();

	virtual void BeginPlay() override;

	void UpdateElectricity();
	// Whether it is a generator or connected to a switched on one that is (recursively)
	bool IsGenerator();
	// Switched on and has electricity
	bool IsElectricity();
	// Feeds this object from another one (it links back), or stops; the electricity is updated once the owner is
	// initialized
	void Connect(AElectric* pElectric);
	void Disconnect(AElectric* pElectric);
	// Switches the object on or off (m_bEnabled); the original has two such setters
	void SetLight(bool bOn);
	void SetLightOn(bool bOn);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AElectric*> m_ConnectTo;   // 0xD0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AElectric*> m_Links;   // 0xE0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool m_bGenerator;   // 0xF0 mask 0xFF

	// Switched on (saved in the placement slots)
	bool m_bEnabled;   // 0xF1
	bool m_bSavedEnabled[2];   // 0xF2
	bool m_bElectricity;   // 0xF4
	// The electricity is cut (AElectric::BlockElectricity)
	bool m_bBlocked;   // 0xF5

private:
	// Placement slots and saved games, bound to the owner's helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
