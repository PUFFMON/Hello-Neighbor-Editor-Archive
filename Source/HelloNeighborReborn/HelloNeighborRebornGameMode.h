#pragma once

#include "HNTypes.h"
#include "HelloNeighborRebornGameMode.generated.h"

class UGraphicSettings;

UCLASS()
class HELLONEIGHBORREBORN_API AHelloNeighborRebornGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	AHelloNeighborRebornGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void RestoreLevel();
	bool IsAutoRestore();
	void SetAutoRestore(bool bAutoRestore);
	void LoadGame(const FString& Name);
	static void LoadGameName(const FString& Name);
	void Save(const FString& Path);

	FSimpleMulticastDelegate OnRestoreLevel;

private:
	UPROPERTY()
	UGraphicSettings* m_pGraphicSettings;

public:
	int32 m_nState;
	int32 m_nRestoreCount;
	float m_fTime;
	bool m_bAutoRestore;
	bool m_bInvertMouseY;
	float m_fSensivityMouse;

	static FString s_LoadName;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UGraphicSettings* GetGraphicSettings() { return m_pGraphicSettings; }

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	float GetSensivityMouse();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void InvertMouseY(bool Invert);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	bool IsInvertMouseY();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetSensivityMouse(float Value);
};
