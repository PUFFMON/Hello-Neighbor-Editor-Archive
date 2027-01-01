// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Fork.generated.h"

class ADevice;
class AForkSegment;
class ASocket;
class UApplyComponent;
class UCableComponent;
class UPhysicsConstraintComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFork : public AElectric
{
	GENERATED_BODY()

public:
	AFork();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginDestroy() override;

	/** Plugs it into a socket, or pulls it out with nullptr. */
	void Connect(ASocket* NewSocket);

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

	void SaveForkState(int32 Slot);
	void LoadForkState(int32 Slot, bool bReset);
	void CompareForkState(int32 Slot, bool& bSame);
	void SaveForkGame(FArchive& Ar);
	void LoadForkGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	UCableComponent* CableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	UPhysicsConstraintComponent* ConstraintComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	ADevice* ChildElectric;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fork")
	ASocket* Socket;

	/** The two remembered states, see UHelperComponent. */
	ASocket* SavedSocket[2];

	UPROPERTY()
	TArray<AForkSegment*> CableActors;
};
