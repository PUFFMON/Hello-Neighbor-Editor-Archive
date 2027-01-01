#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Stand.generated.h"

class UActionComponent;
class UStaticMeshComponent;

enum EStandPartState
{
	SPS_CLOSING,
	SPS_CLOSE,
	SPS_OPENING,
	SPS_OPEN,
};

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
	int32 GetPartsCount();
	bool IsClosing(int32 Index);
	bool IsOpen(int32 Index);
	bool IsOpen();
	bool IsClosed();

	void Open(int32 Index);
	void Open();
	void Close(int32 Index);
	void Close();
	void OpenInstantly(int32 Index);
	void OpenInstantly();
	void CloseInstantly(int32 Index);
	void CloseInstantly();

	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part1StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part2StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part3StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Part4StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part1Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part2Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part3Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FStandPart Part4Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPartsCollision;

	EStandPartState m_eStates[4];
	FRotator m_rStartRotation[4];
	FVector m_vStartLocation[4];
	float m_fProgress[4];
	bool m_bBySosed;
	bool m_bSavedClosed[2][4];

protected:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
