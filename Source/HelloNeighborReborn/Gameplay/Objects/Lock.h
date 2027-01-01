// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Lock.generated.h"

class ADoor;
class UMaterialInterface;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALock : public AFlatActor
{
	GENERATED_BODY()

public:
	ALock();
	virtual void BeginPlay() override;
	const ADoor* GetDoor() const { return m_pDoor; }
	void SetDoor(ADoor* pDoor);
	void Open();
	const TArray<FString>& GetCodes() const { return m_Codes; }

	UFUNCTION(BlueprintPure, Category = "Lock", meta = (DisplayName = "IsOpen"))
	bool IsOpen() const { return m_bOpen; }

#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChange"))
	void OnChange(bool Open);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	UStaticMeshComponent* StaticMeshComponent;

	bool m_bOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock", meta = (DisplayName = "Door"))
	ADoor* m_pSetEditorDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock", meta = (DisplayName = "Codes"))
	TArray<FString> m_Codes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	FSound OpenSound;


private:
	UPROPERTY()
	TArray<UMaterialInterface*> NormalMaterials;

	ADoor* m_pDoor;
};
