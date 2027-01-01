#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "SchoolBoard.generated.h"

class AChildPapep;
class AFlatActor;
class AHuman;
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASchoolBoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ASchoolBoard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool CheckSlots();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot1Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot2Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Slot3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Slot3Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoardZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* DropZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* TeacherZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPaperDropData> Drops;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFlatActor> RewardClass;

	float m_fTime;
	float m_fDropTime;
	AHuman* m_pHuman;
	TArray<AChildPapep*> m_Papers;
	float m_fTeacherTime;
	bool m_bTeacher;

	uint8 Pad_56D[0x3];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
};
