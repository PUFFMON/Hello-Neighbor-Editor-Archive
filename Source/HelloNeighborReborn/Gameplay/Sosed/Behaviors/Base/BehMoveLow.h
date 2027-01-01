// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveLow.generated.h"

class AActor;
class AFlatActor;
class USosedPathFollowingComponent;

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveLow : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveLow();

	UBehMoveLow* FastInit(const FVector& _location, EQueryFilterMode eQueryFilter, bool bIgnoreMoveForced);

	UBehMoveLow* FastInit2(AActor* _pTarget, EQueryFilterMode eQueryFilter, bool bIgnoreMoveForced);

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnHitObject(const AActor* pObject) override;

private:
	FSharedConstNavQueryFilter CreatePathFilter(EQueryFilterMode eFilter);
	void OnFindPath(uint32 quieryId, ENavigationQueryResult::Type result, FNavPathSharedPtr pathPtr);
	void OnMoveBlock(const FHitResult& BlockingImpact);
	void OnMoveFinished(FAIRequestID requestId, const FPathFollowingResult& result);
	bool FindPoint(const FVector& center, float maxRadius, FVector& vOutResult);
	bool IsIntersectWalls(const FVector& point1, const FVector& point2);
	void RotateInNavLinkProxy();
	FVector m_vFinalPoint;
	AActor* m_pTargetObject;
	EQueryFilterMode m_eQueryFilter;

	USosedPathFollowingComponent* m_pPathFollowingComponent;

	FVector m_vOptimalPoint;
	FDelegateHandle m_DelegateHandle;
	FDelegateHandle m_DelegateHandleBlock;
	FAIRequestID m_RequestID;
	uint32 m_nFindRequestID;
	FSharedConstNavQueryFilter SharedNavigationFilter;
	float m_fWaitBuiltNavigation;
	float noMoveTime;
	AFlatActor* m_pBlockActor;
	bool tryAgain;
	bool m_bIgnoreMoveForced;
};
