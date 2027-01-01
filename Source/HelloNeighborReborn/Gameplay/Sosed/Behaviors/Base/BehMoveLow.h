// UBehMoveLow: size 0xE8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "BehMoveLow.generated.h"

class AActor;
class AFlatActor;
class ANavigationData;
class USosedPathFollowingComponent;

// Walks to a location or an actor along one path of the navigation mesh (no doors or windows on the way: UBehMove
// handles them): the goal is a reachable point near the destination with nothing in between, the path is found
// asynchronously with the query filter of the mode (ASosed::CreateQueryFilter), then followed; stuck for 2 seconds he
// looks for a path once more. At an object with Neighbor points (or a control point) he moves the last steps himself
// (UBehMoveForced) and turns to the point's yaw. What blocks his way is pushed away (UBehPushActor, UBehCleanObject).
//
// States: 1 the last steps of the time before (UBehMoveForced), 2 find the goal and the path, 3 waiting for the path,
// 4 following it, 5 there, 13 clearing the way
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

	// A reachable point near a location (the search circle grows by 50 from the capsule radius up to fMaxRadius, 3 times
	// that with mode 4) with no obstacle between it and the location: the nearest one. Mode 4 takes the location itself
	// when there is none.
	bool FindNavPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult);
	// Something big (CheckHeight), or anything static that is not part of an actor, blocks the line between two points
	bool IsObstacle(const FVector& vFrom, const FVector& vTo);
	// The path found (FindPathAsync)
	void OnFindPath(uint32 nQueryID, ENavigationQueryResult::Type Result, FNavPathSharedPtr Path);
	// The path followed (UPathFollowingComponent::OnRequestFinished)
	void OnPathFinished(FAIRequestID RequestID, const FPathFollowingResult& Result);
	// There (or as good as there)
	void Arrived(const FVector& vLocation);
	// What blocks his way (USosedPathFollowingComponent::OnMoveBlocked)
	void OnMoveBlocked(const FHitResult& Hit);
	// Turns him to the nearest nav link
	void RotateToNavLink();

	// Taller than 150 and wider than 150 (bounds of the root component)
	static bool CheckHeight(AActor* pActor);
	// The navigation data of the Neighbor
	static ANavigationData* GetNavData(ASosed* pSosed);

	// Where he goes (the target's location when there is one)
	FVector m_vLocation;   // 0x70
	// What he goes to (null: m_vLocation)
	AActor* m_pTarget;   // 0x80
	// The query filter (ASosed::CreateQueryFilter); mode 4 follows a path that does not reach the goal too
	uint8 m_nFilter;   // 0x88
	USosedPathFollowingComponent* m_pPathFollowing;   // 0x90
	// The end of the path asked for (FindNavPoint)
	FVector m_vGoal;   // 0x98
	FDelegateHandle m_hPathFinished;   // 0xA8
	FDelegateHandle m_hMoveBlocked;   // 0xB0
	FAIRequestID m_RequestID;   // 0xB8
	uint32 m_nQueryID;   // 0xBC
	FSharedConstNavQueryFilter m_QueryFilter;   // 0xC0
	// While the navigation is being built, how long he goes on waiting for it: under 0 he does not wait any more
	float m_fBuildTime;   // 0xD0
	// Waiting for the navigation being built: the time since the last jump. Following the path: the time he has been
	// slower than 5
	float m_fStuckTime;   // 0xD4
	// What blocks his way
	AFlatActor* m_pBlockedBy;   // 0xD8
	// The path was looked for once more
	bool m_bRetried;   // 0xE0
	// No last steps (UBehMoveForced) when the path ends short of the location
	bool m_bNoForced;   // 0xE1

};
