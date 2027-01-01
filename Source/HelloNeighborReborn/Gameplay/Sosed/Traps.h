// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Traps.generated.h"

class ABed;
class ABucket;
class ACamera;
class AChair;
class ACupboard;
class ADoor;
class AFlatActor;
class AHuman;
class AMantrap;
class APoint;
class ATomato;
class AWindow;

/** A place the neighbour visits and where he can set a trap. */
struct FTrapPlace
{
	// At most one of these is set. If none is, the player has crossed his own way here.
	ADoor* Door;
	AWindow* Window;
	ACupboard* Cupboard;
	ABed* Bed;
	APoint* Point;
	FVector Location;

	/** How much the player uses the place, 0 to 1 = the most used one. */
	float Weight;

	/** 0 as soon as the player was there, else 3600. Nothing reads it. */
	float VisitTime;
	int32 Unknown_3C;
	int32 VisitCount;

	/** The player is there right now. */
	bool bInside;

	/** Traps that were set here. */
	TArray<AFlatActor*> Items;

	FTrapPlace()
		: Door(nullptr)
		, Window(nullptr)
		, Cupboard(nullptr)
		, Bed(nullptr)
		, Point(nullptr)
		, Location(FVector::ZeroVector)
		, Weight(0.0f)
		, VisitTime(3600.0f)
		, Unknown_3C(0)
		, VisitCount(0)
		, bInside(false)
	{
	}

	bool IsCrossing() const { return !Door && !Window && !Cupboard && !Bed && !Point; }
};

/** Point where the player has crossed his own way, or several close together. */
struct FTrapCrossing
{
	FVector Location;
	int32 Count;
};

/** Watches where the player walks. Before every new round it sets traps at the places they use most. */
UCLASS()
class HELLONEIGHBORREBORN_API ATraps : public AActor
{
	GENERATED_BODY()

public:
	ATraps();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** The trap manager of the running level, or nullptr. */
	static ATraps* Get();

	/** A door, window, bucket, chair or plug is gone; the traps forget it. */
	void OnActorDestroyed(AActor* Actor);

	/** Sets chairs, buckets, boards, bear traps, cameras and barricades. Called by the game mode for a new round. */
	void NextRound();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<class AMantrap> MantrapClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<class ACamera> CameraClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<class ABucket> BucketClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<class AChair> ChairClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TArray<TSubclassOf<class AFlatActor>> BarricadeClasses;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traps")
	TSubclassOf<class ATomato> TomatoClass;

	/** The player of this level. */
	AHuman* Human;

	/** Where the player has walked since the start of the game. */
	TArray<FVector> Path;
	TArray<FTrapPlace> Places;
	TArray<FTrapCrossing> Crossings;
	float PathTime;

	/** Weight of the most used place before it was divided. */
	float MaxWeight;

private:
	void CreatePlaces();
	const TArray<FTrapCrossing>& FindCrossings();
	bool IsHumanAt(const FVector& Location) const;

	AMantrap* PlaceMantrap(const FVector& Location);
	ACamera* PlaceCamera(const FVector& Location);
	void PlaceBarricade(const FVector& Location, TArray<AFlatActor*>& OutItems);
};
