#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioDream2.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Weather.h"
#include "UMG/Cursor.h"

void AScenarioDream2::NotifyStart()
{
	AWeather* pWeather = AWeather::FindWeather();
	if (pWeather)
	{
		pWeather->ApplyLighting(3);
	}
	StartMatine(TEXT("DreamCity"));
	m_pHuman->GetPlayerController()->PlayerCameraManager->UnlockFOV();
	UCursor* pCursor = UCursor::GetInstance();
	check(pCursor);
	pCursor->Hide();
}

void AScenarioDream2::NotifyFinish(const FString& tag)
{
	if (tag == TEXT("DreamCity"))
	{
		UCursor* pCursor = UCursor::GetInstance();
		check(pCursor);
		pCursor->Show();
		GetGameMode()->RestoreLevel();
	}
}
