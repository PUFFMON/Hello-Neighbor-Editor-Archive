#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Cockshot.generated.h"

class ARifleButton;
class USkeletalMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACockshot : public AElectric
{
	GENERATED_BODY()

public:
	ACockshot();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void Enable();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShowTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HideTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DieTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FCockshotMoveData MoveData;

	int32 m_nState;
	FBox m_Box;
	float m_fHeight;
	float m_fProgress;
	float m_fTimer;
	int32 m_nStay;
	FVector m_vStartLocation;
	FRotator m_rStartRotation;
	ARifleButton* pButton;

private:
	FVector GetMovePoint(float Percent)
	{
		return FVector(FMath::Lerp(m_Box.Min.X, m_Box.Max.X, Percent), m_Box.GetCenter().Y, m_Box.Max.Z);
	}

	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
};
