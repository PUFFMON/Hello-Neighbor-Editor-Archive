#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Tumbler.generated.h"

class AActor;
class UActionComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATumbler : public AElectric
{
	GENERATED_BODY()

public:
	ATumbler();

	virtual void BeginPlay() override;
	virtual void ChangeConnection() override;

	virtual void ChangeTumblerState();

	void NeighborToggle();
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETumblerState m_eState;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOn;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOff;

public:
	AElectric* m_pNotifier;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	ETumblerState GetTumblerState() const;

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeTumblerState(ETumblerState NewState);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnEventAction(AActor* ActionMaker, UPrimitiveComponent* SpecialComponent);

protected:

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTumblerState(ETumblerState State);
};
