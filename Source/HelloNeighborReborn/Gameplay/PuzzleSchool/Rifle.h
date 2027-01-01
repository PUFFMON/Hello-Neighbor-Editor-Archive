// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Rifle.generated.h"

class ABullet;
class ACharacter;
class AHuman;
class ARifleStand;
class UActionComponent;
class UApplyComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

/** The rifle of the shooting range. It has to lie on its stand (ARifleStand) before the player can aim with it. */
UCLASS()
class HELLONEIGHBORREBORN_API ARifle : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifle();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	/** Also works without the stand: the player can shoot with the rifle in the hand. */
	void Shoot(AActor* User);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	FVector HumanDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	FVector BulletDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	float ShotDelay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	TSubclassOf<class ABullet> BulletClass;

	/** The player stands behind it and aims. */
	int32 bUsed;

	/** When there are more than five, the oldest ones disappear. */
	TArray<ABullet*> Bullets;
	AHuman* Human;
	bool bShotKey;
	bool bLeaveKey;
	ARifleStand* Stand;

	/** Where the player stood before. */
	FVector OldLocation;

	/** Time since the last shot. */
	float ShotTime;
};
