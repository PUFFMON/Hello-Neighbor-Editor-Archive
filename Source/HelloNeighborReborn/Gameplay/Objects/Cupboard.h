// ACupboard: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Cupboard.generated.h"

class AActor;
class UActionComponent;
class UAnimationAsset;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A cupboard the player hides in (using it): the blueprint moves its doors as the state goes (OnChangeDoorState)
UCLASS()
class HELLONEIGHBORREBORN_API ACupboard : public AFlatActor
{
	GENERATED_BODY()

public:
	ACupboard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDoorState m_eState;   // 0x4E0

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimOpen;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimClose;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundOpen;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound m_SoundClose;   // 0x508

private:
	// Bound to ActionComponent: the player hides in it, then the blueprint
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	EDoorState GetDoorState() const { return m_eState; }   // flags 0x54020401, parms 0x1

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetDoorState(EDoorState State);   // flags 0x04020401, parms 0x1

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeDoorState(EDoorState NewState);   // flags 0x08080800, parms 0x1

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnEventAction(AActor* ActionMaker, UPrimitiveComponent* SpecialComponent);   // flags 0x08080800, parms 0x10

	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnIsActionComponent(UPrimitiveComponent* Component, bool& Result);   // flags 0x08480800, parms 0x10

public:
	virtual bool IsActionComponent(UPrimitiveComponent* pComponent) override;
};