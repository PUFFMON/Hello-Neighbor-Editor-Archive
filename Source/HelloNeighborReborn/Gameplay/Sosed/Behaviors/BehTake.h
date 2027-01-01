// UBehTake: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTake.generated.h"

class AFlatActor;
class AStand;

// Takes an object into a socket (the hand or the belt): inside a stand (a drawer, a cupboard) he goes to the stand,
// opens it, takes the object and closes it again
UCLASS()
class HELLONEIGHBORREBORN_API UBehTake : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTake();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	// The stand whose bounds hold an object's center
	AStand* CheckStand(AFlatActor* pObject);

	AFlatActor* m_pObject;   // 0x78
	// The stand it lies in (CheckStand)
	AStand* m_pStand;   // 0x80
	ESosedSocket m_eSocket;   // 0x88


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehTake* FastInit(AFlatActor* pTargetActor, ESosedSocket socket);   // flags 0x04020401, parms 0x18
};
