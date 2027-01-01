// UFlatComponent: size 0x340 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "FlatComponent.generated.h"

class AFlatActor;
class ASosed;
class UPrimitiveComponent;
class UTexture2D;

// Mode switches of an object (old mode, new mode)
DECLARE_MULTICAST_DELEGATE_TwoParams(FFlatModeChanged, EFlatMode, EFlatMode);
// Physics hits of the owning object (other actor, normal impulse, hit), broadcast by AFlatActor::OnHit
DECLARE_MULTICAST_DELEGATE_ThreeParams(FFlatHit, AActor*, const FVector&, const FHitResult&);

UCLASS()
class HELLONEIGHBORREBORN_API UFlatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFlatComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AFlatActor* GetFlatActor();
	// Switches the object to a mode (physics, collision, placement). Leaving FM_Suspend for FM_Free releases the
	// suspended objects resting on this one.
	void SetMode(EFlatMode NewMode);
	// Adds a Neighbor point at a world location and yaw (kept relative to the owner)
	void BuildSosedPoint(const FVector& Location, float Yaw);
	// Sets a Neighbor point from a world location and yaw
	void CalcSosedPoint(const FVector& Location, float Yaw, int32 Index);
	// The Neighbor point nearest to the Neighbor (-1: none)
	int32 CalcClosestPoint(ASosed* pSosed);
	// The location of a Neighbor point on the floor below it (the Neighbor's capsule half height above it)
	FVector CalcTargetFloor(ASosed* pSosed, int32 Index);
	// The world location of a Neighbor point
	FVector CalcTargetLocation(int32 Index);
	// The floor location of the Neighbor point nearest to the Neighbor (none: the owner's location)
	FVector CalcTargetLocation(ASosed* pSosed);
	// The world yaw of a Neighbor point
	float CalcTargetYaw(int32 Index);
	// The yaw of the Neighbor point nearest to the Neighbor (none: 0)
	float CalcTargetYaw(ASosed* pSosed);
	// Mobility and simulation of the root primitive for an object type (Type itself is left unchanged)
	void SetType(EFlatType NewType);
	// The physics state of the root primitive as of BeginPlay: simulation by type, collision, damping, gravity, navigation
	void LoadDefaultPhysics();
	// Wakes up the simulated bodies that overlap the bounds of the object
	void WakeNeighbours();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatMode Mode;   // 0xD0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FFlatHandleData Handle;   // 0xD8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatType Type;   // 0x130

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* ItemIcon;   // 0x138

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSosedPoint> SosedPoints;   // 0x140

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatRestore Restore;   // 0x150

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CollideSound;   // 0x158

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FPhysicsProperties PhysicsProperties;   // 0x168

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIgnorePawns;   // 0x169 mask 0xFF

	// Broadcast at the end of SetMode
	FFlatModeChanged OnModeChanged;   // 0x170
	// Broadcast at the start of SetMode, as soon as Mode is set
	FFlatModeChanged OnModeSet;   // 0x1E0
	FFlatHit OnFlatHit;   // 0x250

	// Destroy the object instead of restoring it when the game restores the level
	bool m_bDestroyOnRestore;   // 0x2C0
	// Mode switch after a delay (FM_None: no pending switch)
	EFlatMode m_ePendingMode;   // 0x2C1
	float m_fPendingModeTime;   // 0x2C4
	// Velocities given to the body after a delay (a delay <= 0: none)
	FVector m_vPendingLinearVelocity;   // 0x2C8
	float m_fPendingLinearVelocityTime;   // 0x2D4
	FVector m_vPendingAngularVelocity;   // 0x2D8
	float m_fPendingAngularVelocityTime;   // 0x2E4
	// Damping of the root primitive as of BeginPlay
	float m_fLinearDamping;   // 0x2E8
	float m_fAngularDamping;   // 0x2EC
	// bCanEverAffectNavigation of the owner's primitive components as of BeginPlay
	TMap<UPrimitiveComponent*, bool> m_AffectNavigation;   // 0x2F0

private:
	// Bound to OnFlatHit: a hit releases a suspended object
	void OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit);
};
