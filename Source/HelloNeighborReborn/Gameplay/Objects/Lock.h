// ALock: size 0x530 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lock.generated.h"

class ADoor;
class UMaterialInterface;
class UStaticMeshComponent;

// A lock on a door: locks the door (attached to it) until opened by a lockpick with one of its codes
UCLASS()
class HELLONEIGHBORREBORN_API ALock : public AFlatActor
{
	GENERATED_BODY()

public:
	ALock();

	virtual void BeginPlay() override;

	// Locks a door (attached to it) or opens (null)
	void SetDoor(ADoor* pDoor);
	// Opens the lock (the door is free) with its sound
	void Open();

	ADoor* GetDoor() const { return m_pDoor; }
	// Whether no door is locked
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsOpen() const { return m_bOpen; }

protected:
	// The lock was opened (true) or locked a door (false)
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChange(bool Open);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	bool m_bOpen;   // 0x4D8

	// The door the lock is put on when play starts
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* m_pSetEditorDoor;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> m_Codes;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound OpenSound;   // 0x4F8

	friend class ALockpick;
	friend class UBehRunning;

private:
	UPROPERTY()
	TArray<UMaterialInterface*> NormalMaterials;   // 0x508

	// The locked door
	ADoor* m_pDoor;   // 0x518
	// The locked door per placement slot
	ADoor* m_SavedDoors[2];   // 0x520

	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};
