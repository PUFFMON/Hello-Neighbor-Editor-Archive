#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehToilet.generated.h"

class AToilet;

UCLASS()
class HELLONEIGHBORREBORN_API UBehToilet : public UBehavior
{
	GENERATED_BODY()

public:
	UBehToilet();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	AToilet* m_pToilet;
	float m_fTime;
};
