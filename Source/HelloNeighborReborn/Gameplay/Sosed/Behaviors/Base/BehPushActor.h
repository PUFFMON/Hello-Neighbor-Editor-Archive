// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehPushActor.generated.h"

class AFlatActor;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS()
class HELLONEIGHBORREBORN_API UBehPushActor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehPushActor();

	void Initialize(AFlatActor* pObject);
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;

private:
	AFlatActor* m_pObject;
};
