// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehStun.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehStun : public UBehavior
{
	GENERATED_BODY()

public:
	UBehStun();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehStun* FastInit(float time);


protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

public:
	enum E_STATE
	{
		ES_START,
		ES_STUN,
		ES_END,
	};

private:
	E_STATE state;
	float timer;
};
