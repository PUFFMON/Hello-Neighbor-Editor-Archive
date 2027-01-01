// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "Tumbler.generated.h"

class AActor;
class AFlatActor;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API ATumbler : public AElectric
{
	GENERATED_BODY()

public:
	ATumbler();
	virtual void BeginPlay() override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	virtual void ChangeConnection() override;

	UFUNCTION(BlueprintPure, Category = "Tumbler")
	ETumblerState GetTumblerState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Tumbler")
	void SetTumblerState(ETumblerState State);

	void NeighborChangeTumblerState();
	AFlatActor* GetElectricityChangeObject() const { return m_pElectricityChangeObject; }

protected:
	virtual void ChangeTumblerState(ETumblerState NewState) { }

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeTumblerState"))
	void OnChangeTumblerState(ETumblerState NewState);


private:
	void UpdateData(bool bWithSound);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tumbler", meta = (DisplayName = "StaticMeshComponent"))
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tumbler", meta = (DisplayName = "State"))
	ETumblerState m_eState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tumbler", meta = (DisplayName = "Sound On"))
	FSound m_SoundOn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tumbler", meta = (DisplayName = "Sound Off"))
	FSound m_SoundOff;


private:
	AFlatActor* m_pElectricityChangeObject;
};
