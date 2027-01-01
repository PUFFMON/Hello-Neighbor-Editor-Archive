#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lock.generated.h"

class ADoor;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALock : public AFlatActor
{
	GENERATED_BODY()

public:
	ALock();

	virtual void BeginPlay() override;

	void SetDoor(ADoor* pDoor);
	void Open();

	ADoor* GetDoor() const { return Door; }
	bool IsOpen() const { return Door == nullptr; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere)
	TArray<FSwapMaterial> OpenMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;

	UPROPERTY(EditAnywhere)
	TArray<FString> Codes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OpenSound;

private:
	UPROPERTY()
	TArray<UMaterialInterface*> NormalMaterials;

	ADoor* m_SavedDoors[2];

	void UpdateMaterials();

	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
