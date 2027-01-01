// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/GameMode.h"
#include "Settings/RecoveryData.h"
#include "HelloNeighborRebornGameMode.generated.h"

class UGraphicSettings;
class URecoveryData;

UENUM(BlueprintType)
enum EDayMode
{
	Morning,
	Day,
	Evening,
	Night,
};

UENUM(BlueprintType)
enum ELanguage
{
	Eng,
	Rus,
	Esp,
};

UCLASS(config = Game)
class HELLONEIGHBORREBORN_API AHelloNeighborRebornGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	AHelloNeighborRebornGameMode();
	DECLARE_MULTICAST_DELEGATE(FOnRefreshDelegate);
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "Refresh"))
	void Refresh();

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SaveLevel"))
	void SaveLevel(FSaveParams Param);

	void OpenLevel(const FName& NameScene, bool SaveScene, FSaveParams Param);
	FOnRefreshDelegate OnRefreshDelegate;

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode")
	UGraphicSettings* GetGraphicSettings() { return m_pGraphicSettings; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "GetRecoveryData"))
	URecoveryData* GetRecoveryData() { return m_pRecoveryData; }

	// InvertMouseY
	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "IsInvertMouseY"))
	bool IsInvertMouseY() const { return m_bInvertMouseY; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "InvertMouseY"))
	void InvertMouseY(bool Invert);

	// Sensivity Mouse
	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "GetSensivityMouse"))
	float GetSensivityMouse() const { return m_fSensivityMouse; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SetSensivityMouse"))
	void SetSensivityMouse(float Value);

	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "GetDayMode"))
	EDayMode GetDayMode() const;

	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "GetLanguage"))
	ELanguage GetLanguage() const { return m_eLanguage; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SetLanguage"))
	void SetLanguage(ELanguage Language);

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "NewGame"))
	void NewGame();

	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "IsSaveCurrentLevel"))
	bool IsSaveCurrentLevel() const { return m_bSaveCurrentLevel; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SaveCurrentLevel"))
	void SaveCurrentLevel(bool Save);

	// day mode
	UFUNCTION(BlueprintPure, Category = "HelloNeighborGameMode", meta = (DisplayName = "IsRandomDayMode"))
	bool IsRandomDayMode() const { return m_bRandomDayMode; }

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SetRandomDayMode"))
	void SetRandomDayMode(bool Random);

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SetDayMode"))
	void SetDayMode(EDayMode Mode);


private:
	EDayMode GetRandomDayMode() const;

	UPROPERTY()
	UGraphicSettings* m_pGraphicSettings;

	UPROPERTY()
	URecoveryData* m_pRecoveryData;

	bool m_bInvertMouseY;
	float m_fSensivityMouse;
	TEnumAsByte<EDayMode> m_eDayMode;
	TEnumAsByte<ELanguage> m_eLanguage;
	bool m_bSaveCurrentLevel;
	bool m_bRandomDayMode;
};
