#include "HelloNeighborReborn.h"
#include "UMG/Cursor.h"

UCursor* UCursor::m_pThis = nullptr;

UCursor::UCursor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, m_nCursorType(-1)
{
}

UCursor* UCursor::GetInstance()
{
	return m_pThis;
}

void UCursor::SetCursor(int32 Type)
{
	if (m_nCursorType != Type)
	{
		SetCursorBP(Type);
		m_nCursorType = Type;
	}
}

void UCursor::Show()
{
	ShowBP();
}

void UCursor::Hide()
{
	HideBP();
}

void UCursor::SetThis(UCursor* This)
{
	m_pThis = This;
}
