// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "Framework/Types.h"
#include "FlatComponent.generated.h"

class AFlatActor;
class UTexture2D;

UENUM(BlueprintType)
enum class EFlatMode : uint8
{
	FM_Free,
	FM_Delete,
	FM_Fixed,
	FM_Attached,
	FM_Hold,
	FM_Suspend,
	FM_HandleHuman,
	FM_HandleSosed,
	FM_Inventory,
	FM_None,
};

UENUM(BlueprintType)
enum class EFlatType : uint8
{
	FT_Physic,
	FT_Static,
	FT_Movable,
};

UENUM(BlueprintType)
enum class EFlatRestore : uint8
{
	FR_Never,
	FR_Default,
};

USTRUCT(BlueprintType)
struct FFlatHandleData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatHandleData")
	FRotator Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatHandleData")
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatHandleData")
	FString SosedSocket;

	FFlatHandleData()
	{
		Rotation = FRotator::ZeroRotator;
		Location = FVector::ZeroVector;
	}
};

USTRUCT(BlueprintType)
struct FSosedPoint
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedPoint")
	float DeltaRotationYaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedPoint")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedPoint")
	FString AnimName;

	FSosedPoint()
	{
		DeltaRotationYaw = 0.0f;
		DeltaLocation = FVector::ZeroVector;
	}
};

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnFlatModeChanged, EFlatMode, EFlatMode);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnFlatCollide, AActor*, const FVector&, const FHitResult&);

UCLASS()
class HELLONEIGHBORREBORN_API UFlatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFlatComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	EFlatMode Mode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	FFlatHandleData Handle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	EFlatType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	UTexture2D* ItemIcon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	FSosedPoint SosedPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	EFlatRestore Restore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatComponent")
	FSound CollideSound;

	/** Old mode, new mode. */
	FOnFlatModeChanged OnModeChanged;

	/** The item hit something: other actor, impulse, hit. */
	FOnFlatCollide OnCollide;

	/** Created during the round, so it is deleted when the round restarts. */
	bool bRemoveOnReset;

	/** Mode to switch to after PendingTime, FM_None if there is none. */
	EFlatMode PendingMode;
	float PendingTime;

	/** Set when the player throws the item; applied after ThrowDelay. */
	FVector ThrowVelocity;
	float ThrowDelay;

	// Values the item was placed with
	float DefaultLinearDamping;
	float DefaultAngularDamping;
	TMap<UPrimitiveComponent*, bool> DefaultAffectNavigation;

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetMode(EFlatMode NewMode);
	void SetType(EFlatType NewType);

	/** Wakes up the physics of everything that touches the item. */
	void WakeNeighbours();

	AFlatActor* GetFlatActor() const;

private:
	void ApplyDefaults();
	void ReleaseItemsOnTop();
};
