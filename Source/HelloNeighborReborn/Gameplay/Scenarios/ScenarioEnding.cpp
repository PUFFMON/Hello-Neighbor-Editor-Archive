#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioEnding.h"
#include "Gameplay/Music.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "UMG/Cursor.h"

AScenarioEnding::AScenarioEnding()
{
}

void AScenarioEnding::BeginPlay()
{
	Super::BeginPlay();

	m_nState = 0;
}

// The view moving to the ending view (state 1); there the matinee (state 2)
void AScenarioEnding::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_nState == 1)
	{
		// in half a second
		m_fAlpha += DeltaSeconds * 2.0f;
		if (m_fAlpha >= 1.0f)
		{
			m_fAlpha = 1.0f;
		}
		m_pHuman->GetPlayerController()->SetControlRotation(FMath::Lerp(m_rStartRotation, m_rTargetRotation, m_fAlpha));
		m_pHuman->SetActorLocation(FMath::Lerp(m_vStartLocation, m_vTargetLocation, m_fAlpha) - FVector(0.0f, 0.0f, m_pHuman->BaseEyeHeight));
		// there: the matinee of the ending; the player and the remove objects gone
		if (m_fAlpha >= 1.0f)
		{
			m_nState = 2;
			StartMatine(TEXT("Ending"));
			m_pHuman->Destroy();
			for (int32 i = 0; i < RemoveObjects.Num(); i++)
			{
				RemoveObjects[i]->Destroy();
			}
		}
	}
}

// The matinee of the ending ended: the main menu
void AScenarioEnding::NotifyFinish(const FString& tag)
{
	if (tag == TEXT("Ending") || tag == TEXT("ending"))
	{
		UGameplayStatics::OpenLevel(GetWorld(), TEXT("Mainmenu"));
	}
}

// (the level Blueprint at the end of the level)
void AScenarioEnding::NotifyStart()
{
	m_nState = 1;
	m_fAlpha = 0.0f;
	// the ending view
	m_vTargetLocation = FVector(1034.2f, 1105.3f, 329.6f);
	m_rTargetRotation = FRotator(-13.0f, -88.0f, 0.0f);
	// from the player's eye and view
	m_vStartLocation = m_pHuman->GetActorLocation() + FVector(0.0f, 0.0f, m_pHuman->BaseEyeHeight);
	m_rStartRotation = m_pHuman->GetControlRotation();
	// the player held still: no movement, no cursor, no input, nothing in the hands, no music
	m_pHuman->GetCharacterMovement()->Deactivate();
	UCursor* pCursor = UCursor::GetInstance();
	check(pCursor);
	pCursor->Hide();
	m_pHuman->GetPlayerController()->PlayerCameraManager->UnlockFOV();
	m_pHuman->DisableInput(m_pHuman->GetPlayerController());
	if (m_pHuman->LeftHandleComponent->GetTarget())
	{
		AFlatActor* pTarget = m_pHuman->LeftHandleComponent->GetTarget();
		m_pHuman->LeftHandleComponent->Drop(false, -1);
		pTarget->GetFlatComponent()->SetMode(EFlatMode::FM_Delete);
	}
	AMusic* pMusic = AMusic::FindMusic();
	if (pMusic)
	{
		pMusic->SetTargetMusic(NULL, true);
	}
}
