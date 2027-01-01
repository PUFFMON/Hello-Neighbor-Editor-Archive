// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Rifle.generated.h"

class AActor;
class ABullet;
class UApplyComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARifle : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifle();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle", meta = (DisplayName = "BulletPos"))
	USceneComponent* BulletPos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	int32 MaxBullets;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	FVector BulletDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	float ShotDelay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	TSubclassOf<ABullet> BulletClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rifle")
	FSound ShotSound;


private:
	UPROPERTY()
	TArray<ABullet*> m_Bullets;

	float m_fTimerShot;
};
