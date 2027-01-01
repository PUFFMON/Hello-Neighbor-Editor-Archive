#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMove.generated.h"

class AActor;
class ADoor;
class AFlatActor;
class AMechanic;
class ASwitcher;
class USosedPathFollowingComponent;

UCLASS()
class HELLONEIGHBORREBORN_API UBehMove : public UBehavior
{
	GENERATED_BODY()

public:
	virtual bool OnHit(AActor* pActor) override;
	UBehMove();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	void OnSegment(int32 index, FNavPathSharedPtr& Path);
	bool DetectDoors(TArray<ADoor*>& Doors, const FVector& Location);
	ADoor* FindDoor(const FVector& Location);
	bool DetectMechanics(TArray<AMechanic*>& Mechanics, const FVector& Location);
	ASwitcher* FindActivator(AFlatActor* pActor);
	void TakeSwitcher();
	void MoveLow(uint8 nMode);
	void SetTarget(AActor* pTarget);

	FVector m_vLocation;
	float m_fYaw;
	AActor* m_pTarget;
	FDelegateHandle m_hSegment;
	float m_fTime;
	USosedPathFollowingComponent* m_pPathFollowing;
	ADoor* m_pDoor;
	ASwitcher* m_pSwitcher;
	AMechanic* m_pMechanic;
	TDoubleLinkedList<ASwitcher*> m_Switchers;
	int32 m_nLastSegment;
	int32 m_nBackSegments;
	bool m_bNoForced;
	bool m_bHouseRoute;
};
