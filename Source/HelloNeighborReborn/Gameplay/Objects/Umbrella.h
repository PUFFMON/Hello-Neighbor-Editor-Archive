// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Umbrella.generated.h"

class AActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AUmbrella : public AFlatActor
{
	GENERATED_BODY()

public:
	AUmbrella();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;

	UFUNCTION(BlueprintPure, Category = "Umbrella", meta = (DisplayName = "IsOpen"))
	bool IsOpen() const { return m_bOpen; }


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeState"))
	void OnChangeState(bool NewState);


private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Umbrella", meta = (DisplayName = "StaticMesh"))
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Umbrella")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Umbrella")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Umbrella", meta = (DisplayName = "bOpen"))
	bool m_bOpen;
};
