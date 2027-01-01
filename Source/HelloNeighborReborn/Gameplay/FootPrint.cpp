#include "HelloNeighborReborn.h"
#include "Gameplay/FootPrint.h"
#include "Gameplay/Objects/FlatActor.h"

bool AFootPrint::ScanNoise(FScanResult& Noise, ASosed* pSosed)
{
	if (m_pFlatActor->m_nChangeStates == 0)
	{
		return false;
	}
	m_pFlatActor->m_nChangeStates ^= 1;
	FScanResult Result;
	Result.m_fLoudness = m_pFlatActor->m_fNoise;
	Result.m_vLocation = GetActorLocation();
	Result.m_pObject = m_pFlatActor;
	Result.m_nType = 8;
	Noise = Result;
	return true;
}
