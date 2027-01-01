// UCursor: size 0x250 in the original build, class flags 0x20901080, config Engine

#pragma once

#include "HNTypes.h"
#include "Cursor.generated.h"

// The crosshair widget; its blueprint registers it (SetThis) and draws the cursor types
UCLASS()
class HELLONEIGHBORREBORN_API UCursor : public UUserWidget
{
	GENERATED_BODY()

public:
	UCursor(const FObjectInitializer& ObjectInitializer);

	static UCursor* GetInstance();
	void SetCursor(int32 Type);
	void Show();
	void Hide();

	int32 m_nCursorType;   // 0x248

private:
	static UCursor* m_pThis;

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void HideBP();   // flags 0x08080800, parms 0x0

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void SetCursorBP(int32 Type);   // flags 0x08080800, parms 0x4

protected:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetThis(UCursor* This);   // flags 0x04080401, parms 0x8

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ShowBP();   // flags 0x08080800, parms 0x0
};
