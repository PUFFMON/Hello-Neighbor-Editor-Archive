// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDrink.generated.h"

class ADrink;
class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehDrink : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDrink();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ADrink* pDrink, float* pTime);

	UBehDrink* FastInit(ADrink* _pDrink, AFlatActor* _pRestObject, float _restTime);


protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual void OnDestroy() override;

private:
	ADrink* m_pDrink;
	float m_fTime;
	AFlatActor* pRestObject;
	float restTime;
};
