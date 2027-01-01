#pragma once

#include "HNTypes.h"
#include "FlatComponent.generated.h"

class AFlatActor;
class ASosed;
class UPrimitiveComponent;
class UTexture2D;

DECLARE_MULTICAST_DELEGATE_TwoParams(FFlatModeChanged, EFlatMode, EFlatMode);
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
	void SetMode(EFlatMode NewMode);
	void BuildSosedPoint(const FVector& Location, float Yaw);
	void CalcSosedPoint(const FVector& Location, float Yaw, int32 Index);
	int32 CalcClosestPoint(ASosed* pSosed);
	FVector CalcTargetFloor(ASosed* pSosed, int32 Index);
	FVector CalcTargetLocation(int32 Index);
	FVector CalcTargetLocation(ASosed* pSosed);
	float CalcTargetYaw(int32 Index);
	float CalcTargetYaw(ASosed* pSosed);
	void SetType(EFlatType NewType);
	void LoadDefaultPhysics();
	void WakeNeighbours();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatMode Mode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FFlatHandleData Handle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* ItemIcon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSosedPoint> SosedPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFlatRestore Restore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CollideSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FPhysicsProperties PhysicsProperties;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIgnorePawns;

	FFlatModeChanged OnModeChanged;
	FFlatModeChanged OnModeSet;
	FFlatHit OnFlatHit;

	bool m_bDestroyOnRestore;
	EFlatMode m_ePendingMode;
	float m_fPendingModeTime;
	FVector m_vPendingLinearVelocity;
	float m_fPendingLinearVelocityTime;
	FVector m_vPendingAngularVelocity;
	float m_fPendingAngularVelocityTime;
	float m_fLinearDamping;
	float m_fAngularDamping;
	TMap<UPrimitiveComponent*, bool> m_AffectNavigation;

private:
	void OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit);
};
