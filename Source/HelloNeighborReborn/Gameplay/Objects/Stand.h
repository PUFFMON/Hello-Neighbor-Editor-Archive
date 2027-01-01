// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Stand.generated.h"

class AActor;
class UPrimitiveComponent;
class UStaticMeshComponent;

USTRUCT()
struct FStandPart
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	float OpenTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FSound OpenSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FSound CloseSound;

	FStandPart()
	{
		DeltaLocation = FVector::ZeroVector;
		DeltaRotation = FRotator::ZeroRotator;
		OpenTime = 1.0f;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API AStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AStand();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part1StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part2StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part3StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	UStaticMeshComponent* Part4StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part1Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part2Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part3Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	FStandPart Part4Data;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stand")
	bool bPartsCollision;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void CloseNow();
	void CloseNow(int32 index);
	void OpenNow();
	void OpenNow(int32 index);
	void Close();
	void Close(int32 index);
	void Open();
	void Open(int32 index);
	bool IsOpened() const;
	bool IsOpened(int32 index) const;
	bool IsClosed() const;
	bool IsClosed(int32 index) const;
	bool IsOpening();
	bool IsOpening(int32 index);
	bool IsClosing(int32 index);
	int32 GetPartsCount() const;

	UStaticMeshComponent* GetPartComponent(int32 index);


protected:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	const FRotator& GetCloseRotation(int32 index);
	const FStandPart& GetPartData(int32 index);

public:
	enum E_STATE
	{
		ES_CLOSING,
		ES_CLOSED,
		ES_OPENING,
		ES_OPENED,
	};

private:
	E_STATE state[4];
	FRotator closeRotation[4];
	FVector closeLocation[4];
	float alpha[4];
	bool changedBySosed;
};
