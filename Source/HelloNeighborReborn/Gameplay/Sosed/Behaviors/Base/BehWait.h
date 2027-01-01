#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWait.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehWait : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWait();

	virtual void OnTick(float DeltaTime) override;

	float m_fTime;
};
