// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Blueprint/UserWidget.h"
#include "Cursor.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UCursor : public UUserWidget
{
	GENERATED_BODY()

public:
	UCursor(const FObjectInitializer& ObjectInitializer);

	enum ETypeCursor
	{
		UNKNOWN = -1,
		NORMAL = 0,
		INTERACTIVE = 1,
	};
	static UCursor* GetInstance();
	bool IsVisible() const;
	void Show();
	void Hide();
	void SetCursor(ETypeCursor eType);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void ShowBP();

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void HideBP();

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void SetCursorBP(int32 Type);

	UFUNCTION(BlueprintCallable, Category = "My Interface")
	void SetThis(UCursor* This);


private:
	static UCursor* m_pThis;
	ETypeCursor m_eCursor;
};
