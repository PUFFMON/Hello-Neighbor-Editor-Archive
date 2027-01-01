// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Bulb.generated.h"

class ABulbHolder;
class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABulb : public AElectric
{
	GENERATED_BODY()

public:
	ABulb();

	virtual void BeginPlay() override;

	/** Screws the bulb into a holder. With nullptr it is only let go. */
	void Connect(ABulbHolder* NewHolder);

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);
	void OnSetOn();
	void OnSetOff();
	void DisconnectHolders();

	void SaveBulbState(int32 Slot);
	void LoadBulbState(int32 Slot, bool bReset);
	void CompareBulbState(int32 Slot, bool& bSame);
	void SaveBulbGame(FArchive& Ar);
	void LoadBulbGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	ABulbHolder* BulbHolder;

	/** The two remembered states, see UHelperComponent. */
	ABulbHolder* SavedHolder[2];

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void LightOff();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void LightOn();
};
