// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/FlatActor.h"
#include "MillMagnet.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AMillMagnet : public AFlatActor
{
	GENERATED_BODY()

public:
	AMillMagnet();
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;

	UFUNCTION(BlueprintPure, Category = "MillMagnet", meta = (DisplayName = "GetState"))
	ETumblerState GetState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "MillMagnet", meta = (DisplayName = "SetState"))
	void SetState(ETumblerState State);


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeState"))
	void OnChangeState(ETumblerState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MillMagnet", meta = (DisplayName = "StaticMesh"))
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MillMagnet", meta = (DisplayName = "MagneticObjects"))
	TArray<AFlatActor*> m_MagneticObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MillMagnet", meta = (DisplayName = "State"))
	ETumblerState m_eState;
};
