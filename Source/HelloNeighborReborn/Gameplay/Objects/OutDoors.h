#pragma once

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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void UpdateNavigation();
	bool IsClosed();
	bool IsClosing();
	bool IsOpen();
	bool IsOpening();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door1OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door2OpenDelta;

	ANavLinkProxy* m_pNavLink;
	int32 m_nState;
	float m_fProgress;
	FVector m_vDoor1Start;
	FVector m_vDoor2Start;
};
