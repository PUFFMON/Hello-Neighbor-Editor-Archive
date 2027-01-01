#pragma once

#include "HNTypes.h"
#include "Scenario.generated.h"

class AHelloNeighborRebornGameMode;
class AHuman;
class ASosed;

UCLASS()
class HELLONEIGHBORREBORN_API AScenario : public AActor
{
	GENERATED_BODY()

public:
	AScenario();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DreamIndex;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void OnFinishMatine(const FString& tag);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Start();
	void FindActors();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void StartMatine(const FString& tag);

protected:
	virtual void NotifyFinish(const FString& tag);
	virtual void NotifyStart();

	AHelloNeighborRebornGameMode* GetGameMode();

	AHuman* m_pHuman;
	ASosed* m_pSosed;
	bool m_bStarted;
};
