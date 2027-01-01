// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Mechanic.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AMechanic : public AElectric, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	AMechanic();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	float ActionTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	bool bAffectNavigation;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	bool IsClosed();
	bool IsOpened();
	bool IsClosing();
	bool IsOpening();
	float GetPercent();
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;
	virtual bool IsNavigationRelevant() const override;
	enum E_STATE
	{
		ES_NONE,
		ES_OPENING,
		ES_CLOSING,
		ES_CLOSED,
		ES_OPENED,
	};

private:
	E_STATE state;
	FVector closeLocation;
	FRotator closeRotation;
	float alpha;
	bool firstTick;
	void Prepare();
	void Open();
	void Close();
	void OpenNow();
	void CloseNow();
};
