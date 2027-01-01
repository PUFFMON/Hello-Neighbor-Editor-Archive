// ATumbler: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Tumbler.generated.h"

class AActor;
class UActionComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// An on/off device (TV): while off it cuts the electricity of what it feeds
UCLASS()
class HELLONEIGHBORREBORN_API ATumbler : public AElectric
{
	GENERATED_BODY()

public:
	ATumbler();

	virtual void BeginPlay() override;
	virtual void ChangeConnection() override;

	// The state changed (before the blueprint event)
	virtual void ChangeTumblerState();

	// The Neighbor switches the device back (unnoticed)
	void NeighborToggle();
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E0

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETumblerState m_eState;   // 0x4E8

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOn;   // 0x4F0

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOff;   // 0x500

public:
	// The electric object changed by the player that this device depends on (AElectric::FindNotifier)
	AElectric* m_pNotifier;   // 0x510

private:
	// Bound to ActionComponent
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	ETumblerState GetTumblerState() const;   // flags 0x54020401, parms 0x1

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeTumblerState(ETumblerState NewState);   // flags 0x08080800, parms 0x1

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnEventAction(AActor* ActionMaker, UPrimitiveComponent* SpecialComponent);   // flags 0x08080800, parms 0x10

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnIsActionComponent(UPrimitiveComponent* Component, bool& Result);   // flags 0x08480800, parms 0x10

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTumblerState(ETumblerState State);   // flags 0x04020401, parms 0x1
};
