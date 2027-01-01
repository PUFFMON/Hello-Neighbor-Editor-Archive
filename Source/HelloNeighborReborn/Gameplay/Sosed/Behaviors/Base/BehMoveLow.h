#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "BehMoveLow.generated.h"

class AActor;
class AFlatActor;
class ANavigationData;
class USosedPathFollowingComponent;

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveLow : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveLow();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnHit(AActor* pActor) override;

	bool FindNavPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult);
	bool IsObstacle(const FVector& vFrom, const FVector& vTo);
	void OnFindPath(uint32 nQueryID, ENavigationQueryResult::Type Result, FNavPathSharedPtr Path);
	void OnPathFinished(FAIRequestID RequestID, EPathFollowingResult::Type Result);
	void Arrived(const FVector& vLocation);
	void OnMoveBlocked(const FHitResult& Hit);
	void RotateToNavLink();

	static bool CheckHeight(AActor* pActor);
	static ANavigationData* GetNavData(ASosed* pSosed);

	FVector m_vLocation;
	AActor* m_pTarget;
	uint8 m_nFilter;
	USosedPathFollowingComponent* m_pPathFollowing;
	FVector m_vGoal;
	FDelegateHandle m_hPathFinished;
	FDelegateHandle m_hMoveBlocked;
	FAIRequestID m_RequestID;
	uint32 m_nQueryID;
	FSharedConstNavQueryFilter m_QueryFilter;
	float m_fBuildTime;
	float m_fStuckTime;
	AFlatActor* m_pBlockedBy;
	bool m_bRetried;
	bool m_bNoForced;
	float m_fBestRemainingDistance;
	int32 m_nRecoveryAttempts;
	bool TryRecoverMove();
};
