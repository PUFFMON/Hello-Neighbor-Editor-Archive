// AHelloNeighborRebornGameMode: size 0x4F0 in the original build, class flags 0x2090028C, config Game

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

	// Restores the level: the objects refresh their game data and go back to their first placement (spawned ones are
	// destroyed); when the player is caught (while auto restore is on) and after a saved game was read
	void RestoreLevel();
	bool IsAutoRestore();
	void SetAutoRestore(bool bAutoRestore);
	// Loads a saved game: restarts the level, whose first Tick reads the save
	void LoadGame(const FString& Name);
	// The saved game the next level start reads
	static void LoadGameName(const FString& Name);
	// Saves the game to a file: the number of objects, then for each its name and the state its helper component
	// writes (objects destroyed on restore are not saved)
	void Save(const FString& Path);

	// The level is being restored (the objects refresh their game data)
	FSimpleMulticastDelegate OnRestoreLevel;   // 0x460

private:
	UPROPERTY()
	UGraphicSettings* m_pGraphicSettings;   // 0x4D0

public:
	// 0 from BeginPlay (nothing in the module reads it)
	int32 m_nState;   // 0x4D8
	// The restores since BeginPlay, less one
	int32 m_nRestoreCount;   // 0x4DC
	// The game time, from -60 at BeginPlay
	float m_fTime;   // 0x4E0
	// The level restores itself when the player is caught
	bool m_bAutoRestore;   // 0x4E4
	bool m_bInvertMouseY;   // 0x4E5
	float m_fSensivityMouse;   // 0x4E8

	// The saved game the next level start reads (empty: none)
	static FString s_LoadName;


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UGraphicSettings* GetGraphicSettings() { return m_pGraphicSettings; }   // flags 0x04020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	float GetSensivityMouse();   // flags 0x04020401, parms 0x4

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void InvertMouseY(bool Invert);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	bool IsInvertMouseY();   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetSensivityMouse(float Value);   // flags 0x04020401, parms 0x4
};
