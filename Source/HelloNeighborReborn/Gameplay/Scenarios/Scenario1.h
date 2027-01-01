#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "Scenario1.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API AScenario1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenario1();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FScenario1Data Data;

	int32 m_nState;
	float m_fTime;

private:
	UFUNCTION()
	void OnMatineeEnd();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip() override;

protected:
	virtual void NotifyStart() override;

private:
	void OnHumanAction(bool& bTaken);
};
