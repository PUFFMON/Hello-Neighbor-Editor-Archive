#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSetCamera.generated.h"

class AVideoCamera;

UCLASS()
class HELLONEIGHBORREBORN_API UBehSetCamera : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSetCamera();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AVideoCamera* m_pCamera;
	FVector m_vLocation;
	FVector m_vPosition;
	FVector m_vNormal;
};
