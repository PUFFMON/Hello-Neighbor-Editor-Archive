#pragma once

#include "HNTypes.h"
#include "Cursor.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UCursor : public UUserWidget
{
	GENERATED_BODY()

public:
	UCursor(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	static UCursor* GetInstance();
	static void Register(UCursor* C) { m_pThis = C; }
	void SetCursor(int32 Type);
	void Show();
	void Hide();

	int32 m_nCursorType;

private:
	static TWeakObjectPtr<UCursor> m_pThis;

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void HideBP();

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void SetCursorBP(int32 Type);

protected:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetThis(UCursor* This);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ShowBP();
};
