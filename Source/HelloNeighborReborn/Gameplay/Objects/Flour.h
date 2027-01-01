// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Flour.generated.h"

class ACharacter;
class ASosed;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFootPrint : public ALocationPoint
{
	GENERATED_BODY()

public:
	AFootPrint() {}
	virtual bool IsScannerVisible(FScanResult& Result, ASosed* pSosed) override;
};

// *     AFlour ????
UCLASS()
class HELLONEIGHBORREBORN_API AFlour : public AFlatActor
{
	GENERATED_BODY()

public:
	AFlour();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void BeginDestroy() override;
	virtual void RefreshGameData() override;
	bool IsPutFootPrints() const { return (m_nCurPoint < m_nMaxPoints); }
	void ResetPutFootPrint();
	FVector GetPosLastFootPrint() const;

protected:
	UFUNCTION(BlueprintCallable, Category = "Flour", meta = (DisplayName = "BeginOverlapCharacter"))
	void BeginOverlapCharacter(ACharacter* Character);

	UFUNCTION(BlueprintCallable, Category = "Flour", meta = (DisplayName = "EndOverlapCharacter"))
	void EndOverlapCharacter(ACharacter* Character);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flour", meta = (DisplayName = "StaticMeshComponent"))
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flour", meta = (DisplayName = "Max Points"))
	int32 m_nMaxPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flour", meta = (DisplayName = "Limit FootPrints"))
	int32 m_nLimitFootPrints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flour", meta = (DisplayName = "Step Points"))
	float m_fStepPoints;


private:
	int32 m_nCurPoint;

	UPROPERTY()
	TArray<AFootPrint*> m_FootPrints;

	ACharacter* m_pCharacter;
};
