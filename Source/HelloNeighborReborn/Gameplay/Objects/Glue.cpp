#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Glue.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Sosed.h"

AGlue::AGlue()
	: m_eGlueState(EGlueState::GS_DRY)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AGlue::BeginOverlapCharacter(ACharacter* Character) const
{
	AHuman* pHuman = AHuman::FindHuman();
	ASosed* pSosed = ASosed::FindSosed();
	if (Character == pHuman)
	{
		pHuman->m_bGlue = true;
		pHuman->SetSpeed(pHuman->m_nSpeed);
	}
	else if (Character == pSosed)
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
		pHuman->m_bGlue = false;
		pHuman->SetSpeed(pHuman->m_nSpeed);
	}
	else if (Character == pSosed)
	{
		pSosed->SetGlue(false);
	}
}
