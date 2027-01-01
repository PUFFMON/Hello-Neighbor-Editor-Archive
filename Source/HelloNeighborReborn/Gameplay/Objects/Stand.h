// AStand: size 0x690 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Stand.generated.h"

class UActionComponent;
class UStaticMeshComponent;

// The state of a moving part of a stand
enum EStandPartState
{
	SPS_CLOSING,
	SPS_CLOSE,
	SPS_OPENING,
	SPS_OPEN,
};

// Furniture with up to 4 parts that open and close (drawers, doors): each part moves by its DeltaLocation and
// DeltaRotation in OpenTime seconds
UCLASS()
class HELLONEIGHBORREBORN_API AStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AStand();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UStaticMeshComponent* GetPart(int32 index);
	FStandPart* GetPartData(int32 index);
	// The parts in use: the first ones with a static mesh
	int32 GetPartsCount();
	// A part is closed or closing
	bool IsClosing(int32 Index);
	// A part is open (SPS_OPEN)
	bool IsOpen(int32 Index);
	// Every part is open
	bool IsOpen();
	// Every part is closed (SPS_CLOSE)
	bool IsClosed();

	void Open(int32 Index);
	void Open();
	void Close(int32 Index);
	void Close();
	void OpenInstantly(int32 Index);
	void OpenInstantly();
	void CloseInstantly(int32 Index);
	void CloseInstantly();

	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part1StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part2StaticMeshComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part3StaticMeshComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part4StaticMeshComponent;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part1Data;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part2Data;   // 0x538

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part3Data;   // 0x578

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part4Data;   // 0x5B8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPartsCollision;   // 0x5F8 mask 0xFF

	EStandPartState m_eStates[4];   // 0x5FC
	// Relative placement of the parts at BeginPlay (closed)
	FRotator m_rStartRotation[4];   // 0x60C
	FVector m_vStartLocation[4];   // 0x63C
	// 0: closed, 1: open
	float m_fProgress[4];   // 0x66C
	// The Neighbor uses the stand (its sounds do not alert him)
	bool m_bBySosed;   // 0x67C
	// Per placement slot: which parts are closed
	bool m_bSavedClosed[2][4];   // 0x67D

protected:
	// Bound to ActionComponent
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
