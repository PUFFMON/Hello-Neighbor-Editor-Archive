#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"
#include "Components/BoxComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/PuzzleSchool/Cockshot.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"
#include "Gameplay/PuzzleSchool/RifleTube.h"

ARifleButton::ARifleButton()
{
	Back1Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Back1Zone"));
	Back1Zone->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Back1Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Back1Zone->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	Back1Zone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Back2Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Back2Zone"));
	Back2Zone->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Back2Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Back2Zone->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	Back2Zone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
}

void ARifleButton::BeginPlay()
{
	ASwitcher::BeginPlay();
	m_nState = 0;
	m_pScoreboard = NULL;
	// the score board: linked to one of the electrics the button is connected to
	for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); i++)
	{
		for (int32 j = 0; j < ElectricComponent->m_ConnectTo[i]->ElectricComponent->m_Links.Num(); j++)
		{
			m_pScoreboard = Cast<ARifleScoreboard>(ElectricComponent->m_ConnectTo[i]->ElectricComponent->m_Links[j]);
			if (m_pScoreboard)
			{
				break;
			}
		}
		if (m_pScoreboard)
		{
			break;
		}
	}
}

void ARifleButton::Tick(float DeltaSeconds)
{
	ASwitcher::Tick(DeltaSeconds);
	if (m_nState == 1)
	{
		// waits for the targets to be down
		while (m_Cockshots.Num() > 0)
		{
			if (m_Cockshots[0]->IsValidLowLevel() && !m_Cockshots[0]->IsPendingKill())
			{
				return;
			}
			m_Cockshots.RemoveAt(0);
		}
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_nState = 2;
			m_fTimer = 0.0f;
			if (m_nRound >= Rounds.Num())
			{
				// over: the tube gives the award with the highest score the score board reached
				m_nState = 0;
				ElectricComponent->SetLight(false);
				if (m_pScoreboard)
				{
					ARifleTube* pTube = NULL;
					for (TGameObjectIterator<ARifleTube> It; It; ++It)
					{
						if (It->IsActorInitialized())
						{
							pTube = *It;
							break;
						}
					}
					if (pTube)
					{
						FRoundAward* pAward = NULL;
						for (int32 i = 0; i < Awards.Num(); i++)
						{
							if (m_pScoreboard->m_nScore >= Awards[i].MinScore && (!pAward || Awards[i].MinScore > pAward->MinScore))
							{
								pAward = &Awards[i];
							}
						}
						if (pAward)
						{
							pTube->GiveAward(pAward->AwardClass);
						}
					}
				}
			}
		}
	}
	else if (m_nState == 2)
	{
		if (m_nTarget < Rounds[m_nRound].Spawns.Num())
		{
			// the next target after its pause, lit and running
			m_fTimer += DeltaSeconds;
			if (Rounds[m_nRound].Spawns[m_nTarget].PauseTime <= m_fTimer)
			{
				m_fTimer = 0.0f;
				ACockshot* pCockshot = Cast<ACockshot>(GetWorld()->SpawnActor(Rounds[m_nRound].Spawns[m_nTarget].CockshotClass));
				pCockshot->MoveData = Rounds[m_nRound].Spawns[m_nTarget].MoveData;
				pCockshot->ElectricComponent->Connect(this);
				pCockshot->ElectricComponent->SetLight(true);
				m_Cockshots.Add(pCockshot);
				pCockshot->GetFlatComponent()->m_bDestroyOnRestore = true;
				m_nTarget++;
			}
		}
		else
		{
			m_nRound++;
			m_fTimer = 2.0f;
			m_nState = 1;
		}
	}
}
