// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Mantrap.generated.h"

class ASosed;
class AHuman;
class UActionComponent;
class UStaticMesh;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EMantrapHost : uint8
{
	MH_Sosed,
	MH_Human,
};

/** Bear trap. */
UCLASS()
class HELLONEIGHBORREBORN_API AMantrap : public AFlatActor
{
	GENERATED_BODY()

public:
	AMantrap();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Opens the trap and fixes it to the floor. */
	void Arm(EMantrapHost NewHost);

	/** Snaps shut without catching anybody. */
	void Spring();

	bool IsStandingOn(const ACharacter* Character) const;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);
	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	void SaveMantrapState(int32 Slot);
	void LoadMantrapState(int32 Slot, bool bReset);
	void CompareMantrapState(int32 Slot, bool& bSame);
	void SerializeMantrap(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mantrap")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mantrap")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mantrap")
	UStaticMesh* DefuseStaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mantrap")
	FSound Sound;

	UPROPERTY(Transient)
	UStaticMesh* ActivateStaticMesh;

	/** 1 as soon as it has caught someone or was defused. */
	int32 bSprung;

	AHuman* Human;
	ASosed* Sosed;

	/** Who put the trap there. */
	EMantrapHost Host;

	/** The two remembered states, see UHelperComponent. */
	bool bSavedArmed[2];
	EMantrapHost SavedHost[2];
};
