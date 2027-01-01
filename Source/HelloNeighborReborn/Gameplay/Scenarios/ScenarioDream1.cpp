#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioDream1.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Point.h"
#include "Gameplay/Weather.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

AScenarioDream1::AScenarioDream1()
{
}

void AScenarioDream1::BeginPlay()
{
	Super::BeginPlay();

	m_nState = 0;
	for (int32 i = 0; i < RestoreObjects.Num(); i++)
	{
		RestoreObjects[i]->GetHelperComponent()->TransformSave(0);
	}
}

void AScenarioDream1::NotifyStart()
{
	for (int32 i = 0; i < RestoreObjects.Num(); i++)
	{
		RestoreObjects[i]->GetHelperComponent()->TransformSet(0, true);
	}
	GetGameMode()->SetAutoRestore(false);
	AWeather* pWeather = AWeather::FindWeather();
	if (pWeather)
	{
		pWeather->ApplyLighting(0);
	}
	for (TGameObjectIterator<APoint> It; It; ++It)
	{
		if (It->Type == EPointType::PT_Empty)
		{
			if (It->GetName() == TEXT("PointDreamFirstPerson"))
			{
				UCharacterMovementComponent* pMovement = m_pHuman->GetCharacterMovement();
				pMovement->DisableMovement();
				m_pHuman->SetActorRelativeLocation(It->GetActorLocation());
				m_pHuman->Controller->SetControlRotation(It->GetActorRotation());
				pMovement->SetDefaultMovementMode();
			}
			else if (It->GetName() == TEXT("PointDreamSosed"))
			{
				m_pSosed->TeleportTo(It->GetActorLocation(), It->GetActorRotation());
			}
		}
	}
	m_nState = 1;
}

void AScenarioDream1::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_nState == 1 && m_pHuman && m_pHuman->IsDead() && !GetGameMode()->IsAutoRestore())
	{
		m_pHuman->Reborn();
		NotifyStart();
	}
}
