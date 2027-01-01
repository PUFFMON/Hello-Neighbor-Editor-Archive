#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSleep.generated.h"

class AArmChair;
class ABed;
class UBehAnim;

UCLASS()
class HELLONEIGHBORREBORN_API UBehSleep : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSleep();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor) override;

	ABed* m_pBed;
	AArmChair* m_pArmChair;
	float m_fTime;
	UBehAnim* m_pSleepAnim;
};
