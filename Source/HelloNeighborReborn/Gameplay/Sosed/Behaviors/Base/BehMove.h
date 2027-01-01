// UBehMove: size 0xE8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMove.generated.h"

class AActor;
class ADoor;
class AFlatActor;
class AMechanic;
class ASwitcher;
class USosedPathFollowingComponent;

// Walks to a location or an actor through the house: UBehMoveLow does the walking (the static query filter first, then
// the dynamic one, the one with the traps, the one through everything, when no path is found); the areas of the path's
// segments start what lies on the way: the elevator, a window to jump through, a door to open; a closed mechanic on the
// next points sends him to its switcher first. Inside an elevator he first rides it to the floor nearest to where he
// goes.
//
// States: 6 walking (static filter), 7 walking (dynamic filter), 8 walking (with the traps), 9 and 10 walking (through
// everything), 11 going to a switcher, 12 going to it again, 13 using it or clearing the way, 14 jumping, 15 riding the
// elevator, 47 caught in a trap (set by UBehAttack), 54 at a door
UCLASS()
class HELLONEIGHBORREBORN_API UBehMove : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMove();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	// A path segment starts (USosedPathFollowingComponent::OnMoveSegment)
	void OnSegment(int32 index, FNavPathSharedPtr& Path);
	// The doors at a point that are not open and not blocked, the nearest first
	bool DetectDoors(TArray<ADoor*>& Doors, const FVector& Location);
	// The nearest door at a point that is not blocked
	ADoor* FindDoor(const FVector& Location);
	// The mechanics at a point that are not open
	bool DetectMechanics(TArray<AMechanic*>& Mechanics, const FVector& Location);
	// The switcher that powers an object, through the objects it is connected to (null: it has electricity)
	ASwitcher* FindActivator(AFlatActor* pActor);
	// Uses the switcher found for the mechanic on the way
	void TakeSwitcher();
	// Walks with the query filter of a mode (UBehMoveLow::m_nFilter)
	void MoveLow(uint8 nMode);
	// Another target
	void SetTarget(AActor* pTarget);

	// Where he goes (no target)
	FVector m_vLocation;   // 0x70
	// The yaw he turns to at the end (360 or more: none)
	float m_fYaw;   // 0x7C
	// What he goes to (null: m_vLocation)
	AActor* m_pTarget;   // 0x80
	FDelegateHandle m_hSegment;   // 0x88
	// The time he has been the top behavior himself (no child)
	float m_fTime;   // 0x90
	USosedPathFollowingComponent* m_pPathFollowing;   // 0x98
	// The door on the way
	ADoor* m_pDoor;   // 0xA0
	// The switcher of the mechanic on the way, and the mechanic
	ASwitcher* m_pSwitcher;   // 0xA8
	AMechanic* m_pMechanic;   // 0xB0
	// The switchers he went to
	TDoubleLinkedList<ASwitcher*> m_Switchers;   // 0xB8
	// The last segment started
	int32 m_nLastSegment;   // 0xD8
	// The times a segment before the last one started
	int32 m_nBackSegments;   // 0xDC
	// Handed to UBehMoveLow::m_bNoForced
	bool m_bNoForced;   // 0xE0

};