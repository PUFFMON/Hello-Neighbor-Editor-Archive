// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "RecoveryData.generated.h"

class AHelloNeighborRebornGameMode;
class UWorld;

UENUM(BlueprintType)
enum class ESaveParams : uint8
{
	SP_SaveAll UMETA(DisplayName = "SaveAll"),
	SP_OnlyPlayer UMETA(DisplayName = "OnlyPlayer"),
};

USTRUCT()
struct FSaveParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveParams", meta = (DisplayName = "SaveObjects"))
	bool SaveObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveParams", meta = (DisplayName = "SavePlayer"))
	bool SavePlayer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveParams", meta = (DisplayName = "SaveNeighbor"))
	bool SaveNeighbor;

	FSaveParams() { SaveObjects = SavePlayer = SaveNeighbor = true; }
};

UCLASS()
class HELLONEIGHBORREBORN_API URecoveryData : public UObject
{
	GENERATED_BODY()

public:
	URecoveryData();

	void Init(AHelloNeighborRebornGameMode* pGameMode);

	UFUNCTION(BlueprintCallable, Category = "RecoveryData", meta = (DisplayName = "Load"))
	void Load(UWorld* pWorld);

	UFUNCTION(BlueprintCallable, Category = "RecoveryData", meta = (DisplayName = "Save"))
	void Save(const FString& srLevel, FSaveParams Param);

	bool IsLoadObjects() const { return m_bLoadObjects; }
	void SetLoadObjects(bool bResult);
	void DeleteSaveFile();
	virtual void PostLoad() override;

private:
	AHelloNeighborRebornGameMode* m_pGameMode;
	FString m_srJSON;
	TSharedPtr<FJsonObject> m_pRoot;
	bool m_bLoadObjects;
};
