// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Glue.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

AGlue::AGlue()
{
	m_eState = EGlueState::GS_DRY;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AGlue::SetGlueState(EGlueState State)
{
	m_eState = State;
}

void AGlue::BeginOverlapCharacter(ACharacter* Character) const
{
	AHuman* pHuman = AHuman::FindHuman();
	ASosed* pSosed = ASosed::FindSosed();
	if (Character == pHuman)
	{
		pHuman->SetGlue(true);
	}
	if (Character == pSosed)
	{
		pSosed->SetGlue(true);
	}
}

void AGlue::EndOverlapCharacter(ACharacter* Character) const
{
	AHuman* pHuman = AHuman::FindHuman();
	ASosed* pSosed = ASosed::FindSosed();
	if (Character == pHuman)
	{
		pHuman->SetGlue(false);
	}
	if (Character == pSosed)
	{
		pSosed->SetGlue(false);
	}
}
