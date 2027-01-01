// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "UMG/Cursor.h"

UCursor* UCursor::m_pThis = nullptr;

UCursor::UCursor(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	m_eCursor = UNKNOWN;
}

UCursor* UCursor::GetInstance()
{
	return m_pThis;
}

bool UCursor::IsVisible() const
{
	return true;
}

void UCursor::Show()
{
	ShowBP();
}

void UCursor::Hide()
{
	HideBP();
}

void UCursor::SetCursor(ETypeCursor eType)
{
	if (m_eCursor != eType)
	{
		SetCursorBP((int32)eType);
		m_eCursor = eType;
	}
}

void UCursor::SetThis(UCursor* This)
{
	m_pThis = This;
}
