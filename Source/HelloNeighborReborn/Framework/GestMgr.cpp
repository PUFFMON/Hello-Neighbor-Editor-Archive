#include "HelloNeighborReborn.h"
#include "Framework/GestMgr.h"

AGestMgr::AGestMgr()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGestMgr::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Empty();

	FKey Keys[2];
	Keys[0] = FKey("LeftMouseButton");
	Keys[1] = FKey("RightMouseButton");
	APlayerController* pController = GetWorld()->GetFirstPlayerController();
	FVector2D MousePosition;
	if (GetWorld()->GetFirstLocalPlayerFromController()->ViewportClient->GetMousePosition(MousePosition))
	{
		for (int32 i = 0; i < 2; i++)
		{
			FGestState& State = m_States[i];
			if (pController->IsInputKeyDown(Keys[i]))
			{
				if (!State.bPressed)
				{
					State.StartPosition = MousePosition;
					State.bPressed = true;
					State.Events[0] = new FGestEvent(MousePosition, 0);
				}
				State.Events[2] = new FGestEvent(MousePosition, 2);
			}
			else if (State.bPressed)
			{
				State.bPressed = false;
				State.Events[1] = new FGestEvent(MousePosition, 1);
				State.Events[2] = new FGestEvent(MousePosition, 2);
				if (FVector2D::Distance(MousePosition, State.StartPosition) < 5.0f)
				{
					State.Events[3] = new FGestEvent(MousePosition, 3);
				}
			}
		}
	}
}

AGestMgr* AGestMgr::FindGestMgr()
{
	AGestMgr* pGestMgr = nullptr;
	for (TGameObjectIterator<AGestMgr> It; It; ++It)
	{
		pGestMgr = *It;
	}
	return pGestMgr;
}

void AGestMgr::Empty()
{
	for (int32 i = 0; i < 2; i++)
	{
		for (int32 j = 0; j < 4; j++)
		{
			if (m_States[i].Events[j])
			{
				delete m_States[i].Events[j];
				m_States[i].Events[j] = nullptr;
			}
		}
	}
}