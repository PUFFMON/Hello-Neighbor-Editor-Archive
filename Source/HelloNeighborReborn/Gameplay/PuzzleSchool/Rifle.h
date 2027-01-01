// ARifle: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Rifle.generated.h"

class ABullet;
class AHuman;
class ARifleStand;
class UActionComponent;
class UApplyComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

// The shooting range rifle: applied to a stand it lies on it (RiffleDelta) and powers it; used there the player
// stands at it (HumanDelta) unable to move, aims it with the view (pitch within 30 degrees) and shoots bullets on the
// left mouse button (or interacting) every ShotDelay seconds; E lets the player go
UCLASS()
class HELLONEIGHBORREBORN_API ARifle : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector HumanDelta;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BulletDelta;   // 0x4EC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShotDelay;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ABullet> BulletClass;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound ShotSound;   // 0x510

	// 0: free, 1: the player shoots with it
	int32 m_nState;   // 0x520
	// The bullets shot (beyond 5 the free ones are destroyed)
	TArray<ABullet*> m_Bullets;   // 0x528
	// The player shooting
	AHuman* m_pHuman;   // 0x538
	// The left mouse button / E were down (they act when pressed)
	bool m_bFire;   // 0x540
	bool m_bExit;   // 0x541
	// The stand it lies on
	ARifleStand* m_pStand;   // 0x548
	// Where the player stood before shooting
	FVector m_vHumanLocation;   // 0x550
	// Since the last shot
	float m_fShotTime;   // 0x55C

private:
	// Bound to the apply component: the player puts it on a stand
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	// Bound to the action component: on a stand the player starts shooting
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	// Bound to the flat component: taken off the stand
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Bound to the interactive component (pressed and released) and called on the left mouse button: shoots
	void OnInteractChanged(AActor* pActor);
};
