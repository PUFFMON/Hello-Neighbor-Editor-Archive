#include "HelloNeighborReborn.h"
#include "Gameplay/LocationPoint.h"
#include "Gameplay/Objects/FlatActor.h"

ALocationPoint::ALocationPoint()
	: m_pFlatActor(nullptr)
{
	PrimaryActorTick.bCanEverTick = false;
	m_pSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
	RootComponent = m_pSceneComponent;
}

bool ALocationPoint::ScanNoise(FScanResult& Noise, ASosed* pSosed)
{
	const FVector Location = GetActorLocation();
	const FVector FlatLocation = m_pFlatActor->GetActorLocation();
	SetActorLocation(FlatLocation);
	if (!m_pFlatActor->m_bInSosedHand && m_pFlatActor->m_fNoiseDelay < 0.0f && FVector::Dist(Location, FlatLocation) > 50.0f && m_pFlatActor->IsInHome(pSosed))
	{
		Noise.m_fLoudness = m_pFlatActor->m_fNoise;
		Noise.m_vLocation = Location;
		return true;
	}
	return false;
}
