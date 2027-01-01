// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMove.generated.h"

class AActor;
class ADoor;
class AFlatActor;
class USosedPathFollowingComponent;

enum class EQueryFilterMode : uint8
{
	Static,
	Dynamic,
	DynamicBlock,
	DynamicTraps,
	Improvisation,
};

UCLASS()
class HELLONEIGHBORREBORN_API UBehMove : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMove();

	UBehMove* FastInit(const FVector& _location, float _rotationYaw);

	UBehMove* FastInit2(AActor* _pTarget, float _rotationYaw);

	void Initialize(AActor* pTarget);
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void IgnoreMoveForced();

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnHitObject(const AActor* pObject) override;
	virtual void OnDestroy() override;

private:
	void OnSetMoveSegment(int32 index, const FNavPathSharedPtr& path);
	void OnMoveFinished(FAIRequestID requestId, const FPathFollowingResult& result);
	void OnMoveBlock(const FHitResult& BlockingImpact);
	bool DetectClosedDoors(TArray<ADoor*>& Doors, const FVector& Point);
	ADoor* GetDoorInArea(const FVector& Point);
	void Move(EQueryFilterMode eFilter);
	void RotateInNavLinkProxy();
	FSharedConstNavQueryFilter CreatePathFilter(EQueryFilterMode eFilter);
	bool FindPoint(const FVector& center, float maxRadius, FVector& vOutResult);
	bool IsIntersectWalls(const FVector& point1, const FVector& point2);
	bool FindEndPoint();
	FVector m_vLocation;
	float m_RotationYaw;
	AActor* m_pTargetActor;
	FDelegateHandle m_DelegateHandle;
	FDelegateHandle m_HandleMoveFinished;
	FDelegateHandle m_DelegateHandleBlock;
	float m_fTimerSleep;

	USosedPathFollowingComponent* m_pPathFollowingComponent;

	ADoor* m_pDoor;
	TDoubleLinkedList<AFlatActor*> targetsStack;
	int32 m_nNextSegment;
	int32 m_nCountBreakPath;
	bool m_bFindEndPont;
	FAIRequestID m_RequestID;
	FVector m_vOptimalPoint;
	AFlatActor* m_pBlockActor;
	EQueryFilterMode m_eQueryFilter;
	float m_fWaitBuiltNavigation;
	float noMoveTime;
	int32 m_nCountTry;
	float m_fWaitNewTry;
	uint32 m_nFindRequestID;
	FNavPathSharedPtr m_Path;
};
