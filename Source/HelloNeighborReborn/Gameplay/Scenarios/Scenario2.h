#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "Scenario2.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API AScenario2 : public AScenario
{
	GENERATED_BODY()

public:
	AScenario2();

	virtual void BeginPlay() override;
	virtual void Destroyed() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FScenario2Data Data;

	int32 m_nState;
	int32 m_nSosedState;
	float m_fTime;
	FDelegateHandle m_hAction;

private:
	UFUNCTION()
	void OnCupboardMatineeEnd();

private:
	UFUNCTION()
	void OnMatineeEnd();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip() override;

protected:
	virtual void NotifyStart() override;

private:
	void OnActionPressed(bool& bTaken);
	void SosedAttack(bool bTeleport);
	void SosedTutorial();
};
