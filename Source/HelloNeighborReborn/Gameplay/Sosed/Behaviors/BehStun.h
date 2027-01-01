#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehStun.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehStun : public UBehavior
{
	GENERATED_BODY()

public:
	UBehStun();

	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	int32 m_nState;
	float m_fTime;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehStun* FastInit(float time);
};
