#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "BoardMagnet.generated.h"

class AFlatActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABoardMagnet : public AFlatActor
{
	GENERATED_BODY()

public:
	ABoardMagnet();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Key;

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
};
