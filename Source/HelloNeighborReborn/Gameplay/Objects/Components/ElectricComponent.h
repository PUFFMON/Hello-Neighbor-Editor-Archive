#pragma once

#include "HNTypes.h"
#include "ElectricComponent.generated.h"

class AElectric;

UCLASS()
class HELLONEIGHBORREBORN_API UElectricComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UElectricComponent();

	virtual void BeginPlay() override;

	void UpdateElectricity();
	bool IsGenerator();
	bool IsElectricity();
	void Connect(AElectric* pElectric);
	void Disconnect(AElectric* pElectric);
	void SetLight(bool bOn);
	void SetLightOn(bool bOn);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AElectric*> m_ConnectTo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AElectric*> m_Links;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool m_bGenerator;

	bool m_bEnabled;
	bool m_bSavedEnabled[2];
	bool m_bElectricity;
	bool m_bBlocked;

private:
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
