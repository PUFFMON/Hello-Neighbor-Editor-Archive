#pragma once

#include "Gameplay/Objects/Electric.h"
#include "AI/Navigation/NavRelevantInterface.h"
#include "Mechanic.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AMechanic : public AElectric, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	AMechanic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
	virtual bool IsNavigationRelevant() const override;

	void CloseInstantly();
	void OpenInstantly();
	void Prepare();
	bool IsClosed();
	bool IsClosing();
	bool IsOpen();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActionTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAffectNavigation;

	int32 m_nState;
	FVector m_vStartLocation;
	FRotator m_StartRotation;
	float m_fProgress;
	uint8 Pad_530[0x10];
};