// AFlour: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Flour.generated.h"

class AFootPrint;
class UStaticMeshComponent;

// Flour on the floor: a character walking out of it leaves footprints (m_nMaxPoints each time, m_nLimitFootPrints in
// all, one each m_fStepPoints); the Neighbor sees them and follows them
UCLASS()
class HELLONEIGHBORREBORN_API AFlour : public AFlatActor
{
	GENERATED_BODY()

public:
	AFlour();

	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;

	// The last footprint's location, else the flour's
	FVector GetLastPoint();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 m_nMaxPoints;   // 0x4D8

	friend class AHuman;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 m_nLimitFootPrints;   // 0x4DC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fStepPoints;   // 0x4E0

public:
	// The footprints left since the character walked out of it
	int32 m_nPoints;   // 0x4E4

private:
	UPROPERTY()
	TArray<AFootPrint*> m_FootPrints;   // 0x4E8

public:
	// The character leaving footprints
	ACharacter* m_pCharacter;   // 0x4F8

protected:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void BeginOverlapCharacter(ACharacter* Character);   // flags 0x04080401, parms 0x8

	UFUNCTION(BlueprintCallable, Category = "Default")
	void EndOverlapCharacter(ACharacter* Character);   // flags 0x04080401, parms 0x8
};
