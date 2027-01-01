#include "HelloNeighborReborn.h"
#include "UMG/Cursor.h"
#include "Components/Image.h"

TWeakObjectPtr<UCursor> UCursor::m_pThis;

UCursor::UCursor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, m_nCursorType(-1)
{
}

UCursor* UCursor::GetInstance()
{
	return m_pThis.IsValid() ? m_pThis.Get() : nullptr;
}

void UCursor::NativeConstruct()
{
	m_pThis = this;
	m_nCursorType = -1;
	Super::NativeConstruct();
	SetCursor(0);
	if (UImage* CursorImage = Cast<UImage>(GetWidgetFromName(TEXT("ImageCursor"))))
	{
		CursorImage->SetRenderScale(FVector2D(0.5f, 0.5f));
		CursorImage->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 0.5f));
	}
}

void UCursor::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (UImage* CursorImage = Cast<UImage>(GetWidgetFromName(TEXT("ImageCursor"))))
	{
		const float Target = m_nCursorType == 1 ? 1.0f : 0.5f;
		const float Scale = FMath::FInterpConstantTo(CursorImage->RenderTransform.Scale.X, Target, InDeltaTime, 2.5f);
		CursorImage->SetRenderScale(FVector2D(Scale, Scale));
		CursorImage->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, Scale));
	}
}

void UCursor::NativeDestruct()
{
	if (m_pThis.Get() == this) m_pThis.Reset();
	Super::NativeDestruct();
}

void UCursor::SetCursor(int32 Type)
{
	if (m_nCursorType != Type)
	{
		if (!GetWidgetFromName(TEXT("ImageCursor"))) SetCursorBP(Type);
		m_nCursorType = Type;
	}
}

void UCursor::Show()
{
	if (!IsValidLowLevel() || IsPendingKill())
	{
		return;
	}
	ShowBP();
}

void UCursor::Hide()
{
	HideBP();
}

void UCursor::SetThis(UCursor* This)
{
	if (!m_pThis.IsValid()) m_pThis = This;
}
