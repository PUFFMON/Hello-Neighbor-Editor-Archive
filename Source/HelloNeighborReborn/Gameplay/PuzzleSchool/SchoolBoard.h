// ASchoolBoard: size 0x570 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "SchoolBoard.generated.h"

class AChildPapep;
class AFlatActor;
class AHuman;
class UBoxComponent;
class UStaticMeshComponent;

// The school board puzzle: while the player stands at the board facing it and no teacher (a dummy) is in the teacher
// zone, children throw paper objects (Drops) at the board from the drop zone; the three slots take board magnets with
// their keys: all in place (and no rifle yet), the reward appears in front of the player. A hard hit knocks the
// magnets off.
UCLASS()
class HELLONEIGHBORREBORN_API ASchoolBoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ASchoolBoard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Each slot holds the board magnet with its key, and there is no rifle yet
	bool CheckSlots();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot1;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot1Key;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot2;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot2Key;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot3;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot3Key;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoardZone;   // 0x518

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* DropZone;   // 0x520

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* TeacherZone;   // 0x528

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPaperDropData> Drops;   // 0x530

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlatActor> RewardClass;   // 0x540

	// Not used by this version (cleared at BeginPlay)
	float m_fTime;   // 0x548
	// Until the next paper (0.25-0.75 seconds)
	float m_fDropTime;   // 0x54C
	AHuman* m_pHuman;   // 0x550
	// The papers thrown (the free ones are removed beyond 15)
	TArray<AChildPapep*> m_Papers;   // 0x558
	// Until the next teacher check (every second)
	float m_fTeacherTime;   // 0x568
	// A teacher (a dummy) is in the teacher zone
	bool m_bTeacher;   // 0x56C

	// 0x56D - 0x570: padding
	uint8 Pad_56D[0x3];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
};
