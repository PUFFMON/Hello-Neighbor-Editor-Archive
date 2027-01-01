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

UCLASS()
class HELLONEIGHBORREBORN_API ARifle : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector HumanDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BulletDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShotDelay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ABullet> BulletClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound ShotSound;

	int32 m_nState;
	TArray<ABullet*> m_Bullets;
	AHuman* m_pHuman;
	bool m_bFire;
	bool m_bExit;
	ARifleStand* m_pStand;
	FVector m_vHumanLocation;
	float m_fShotTime;

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnInteractChanged(AActor* pActor);
};
