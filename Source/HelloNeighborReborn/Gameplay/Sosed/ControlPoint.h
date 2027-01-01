// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "ControlPoint.generated.h"

class UArrowComponent;
class UBillboardComponent;

UENUM(BlueprintType)
enum EControlPointState
{
	PS_POINT_NOT_VERIFIED,
	PS_POINT_VERIFIED,
};

UCLASS()
class HELLONEIGHBORREBORN_API AControlPoint : public AActor
{
	GENERATED_BODY()

public:
	AControlPoint();
	EControlPointState GetState() const { return m_eState; }
	void SetState(EControlPointState eState);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ControlPoint")
	UArrowComponent* ArrowComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ControlPoint")
	UBillboardComponent* SpriteComponent;


private:
	EControlPointState m_eState;
	bool m_bVisibleScene;
};
