// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "OutDoors.generated.h"

class ANavLinkProxy;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AOutDoors : public AFlatActor
{
	GENERATED_BODY()

public:
	AOutDoors();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* Door1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* Door2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	FVector Door1OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	FVector Door2OpenDelta;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void Open();
	void Close();
	bool IsClosed();
	bool IsOpened();
	bool IsOpening();
	bool IsClosing();

private:
	ANavLinkProxy* pLinkProxy;

public:
	enum E_STATE
	{
		ES_OPENED,
		ES_CLOSED,
		ES_OPENING,
		ES_CLOSING,
	};

private:
	E_STATE state;
	float alpha;
	FVector door1CloseLocation;
	FVector door2CloseLocation;
	void UpdatePathProxys();
};
