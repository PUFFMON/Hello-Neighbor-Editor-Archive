#pragma once

#include "Gameplay/Objects/Stand.h"
#include "Cupboard.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API ACupboard : public AStand
{
	GENERATED_BODY()

public:
	ACupboard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	EDoorState GetDoorState();
	void SetDoorState(EDoorState State);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Part1DeltaCloseRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Part2DeltaCloseRotation;

private:
	void OnCupboardAction(AActor* pActor, UPrimitiveComponent* pComponent);

	int32 m_nHideState;
	float m_fHideAlpha;
	bool m_bHidden[2];
};
