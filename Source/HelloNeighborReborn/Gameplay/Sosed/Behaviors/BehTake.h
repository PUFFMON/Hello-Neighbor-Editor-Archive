#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTake.generated.h"

class AFlatActor;
class AStand;

UCLASS()
class HELLONEIGHBORREBORN_API UBehTake : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTake();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AStand* CheckStand(AFlatActor* pObject);

	AFlatActor* m_pObject;
	AStand* m_pStand;
	ESosedSocket m_eSocket;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehTake* FastInit(AFlatActor* pTargetActor, ESosedSocket socket);
};
