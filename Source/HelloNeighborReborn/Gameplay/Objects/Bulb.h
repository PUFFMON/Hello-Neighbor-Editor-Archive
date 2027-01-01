// ABulb: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Bulb.generated.h"

class ABulbHolder;
class UApplyComponent;
class ULightComponent;
class UStaticMeshComponent;

// A bulb: screwed into a bulb holder (applied to it) it is fed by the holder and lights while it has electricity
UCLASS()
class HELLONEIGHBORREBORN_API ABulb : public AElectric
{
	GENERATED_BODY()

public:
	ABulb();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void PostBeginPlay() override;
	virtual void ChangeConnection() override;

	// Screws the bulb into a holder (fixed in its place, fed by it), or nowhere (free)
	void SetBulbHolder(ABulbHolder* pHolder);
	// Whether the light reaches the Neighbor (debug: draws the lit space; nothing calls it in this build)
	bool IsSosedInLight();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABulbHolder* BulbHolder;   // 0x4E8

	// BulbHolder per placement slot
	ABulbHolder* trueBulbHolder[2];   // 0x4F0
	// The first Tick passed: switching the light from then on is a change the Neighbor can notice
	bool m_bTicked;   // 0x500
	// The lit space, from BeginPlay: the corners of the light's square at the bulb (0-3) and at the floor (4-7), and
	// the center (8); the corners are pulled in to whatever the light hits from the center
	TArray<FVector> m_Points;   // 0x508

private:
	// The lit space below the light (m_Points)
	void CalculateLight();
	void OffLight();
	void OnLight();
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void GetLight(ULightComponent*& pLight);   // flags 0x08480800, parms 0x8

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void LightOff();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void LightOn();   // flags 0x08020800, parms 0x0
};
