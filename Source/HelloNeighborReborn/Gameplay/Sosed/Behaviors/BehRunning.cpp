#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehRunning.h"
#include "Matinee/MatineeActor.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Framework/GuiElements.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Music.h"
#include "Gameplay/Point.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "UMG/Cursor.h"
#include "UMG/GameplayHUD.h"
#include "UMG/Inventory.h"

UBehRunning::UBehRunning()
{
	m_strName = TEXT("BehRunning");
}

// The child done (interrupted: nothing):
//   9 at the bed: the final animation under it (10)
//   10 the animation over: to the end point (11); the switchers powering the garages' mechanic doors turned off
void UBehRunning::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 9)
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.FinalUnderBed;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = true;
		m_nState = 10;
		return;
	}
	if (m_nState == 10)
	{
		// (the original build walks all the chairs here without looking at them, then deletes the null chair it kept:
		// it crashes at this point. The crash is the only thing left out.)
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		int32 nCount = 0;
		pMove->m_pTarget = m_pSosed->RunningData.EndPoint;
		pMove->m_fYaw = 360.0f;
		m_nState = 11;
		for (TGameObjectIterator<ASwitcher> It; It; ++It)
		{
			if (It->IsActorInitialized())
			{
				for (int32 i = 0; i < m_pSosed->RunningData.GaragesData.Num(); i++)
				{
					if (m_pSosed->RunningData.GaragesData[i].MechanicDoor->GetElectricComponent()->m_ConnectTo[0] == *It)
					{
						nCount++;
						It->GetElectricComponent()->SetLightOn(false);
					}
				}
				if (nCount >= m_pSosed->RunningData.GaragesData.Num())
				{
					break;
				}
			}
		}
	}
}

// The garages' mechanic doors leave the navigation alone, the keys have no code; the start matinee played with the
// chase music, the fear off; a flashlight spawned in his hand
void UBehRunning::OnStart()
{
	Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->SetAutoRestore(false);
	m_hUseLockpick = m_pHuman->OnUseLockpick.AddUObject(this, &UBehRunning::OnApplyLockpick);
	for (int32 i = 0; i < m_pSosed->RunningData.GaragesData.Num(); i++)
	{
		m_pSosed->RunningData.GaragesData[i].MechanicDoor->bAffectNavigation = false;
	}
	for (int32 i = 0; i < m_pSosed->RunningData.KeysData.Num(); i++)
	{
		for (int32 j = 0; j < m_pSosed->RunningData.KeysData[i].KeysGroup.Num(); j++)
		{
			m_pSosed->RunningData.KeysData[i].KeysGroup[j]->Code = TEXT("");
		}
	}
	m_pSosed->RunningData.StartMatinee->OnStop.AddDynamic(this, &UBehRunning::OnMatineeEnd);
	UFlatStatics::PlayMatinee(m_pSosed->RunningData.StartMatinee, m_pSosed->RunningData.MatineeCamera);
	m_nState = 0;
	AMusic::FindMusic()->SetTargetMusic(m_pSosed->RunningData.Music, false);
	m_pHuman->SetFear(false);
	m_bHidden = false;
	m_pFinal = NULL;
	m_pFlashlight = Cast<AFlashlight>(GetWorld()->SpawnActor(m_pSosed->RunningData.FlashlightClass, &FVector::ZeroVector, &FRotator::ZeroRotator));
	m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pFlashlight);
	m_pFlashlight->GetInteractiveComponent()->SetIsInteract(m_pSosed, true);
}

// The flashlight released and destroyed (also when there is none: crashes like the original)
void UBehRunning::OnDestroy()
{
	m_pHuman->OnUseLockpick.Remove(m_hUseLockpick);
	Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->SetAutoRestore(true);
	AMusic::FindMusic()->SetTargetMusic(NULL, false);
	m_pHuman->SetFear(true);
	m_pSosed->RunningData.StartMatinee->OnStop.RemoveDynamic(this, &UBehRunning::OnMatineeEnd);
	if (m_pFinal)
	{
		Cast<AGameplayHUD>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetHUD())->GetRoot()->Remove(m_pFinal);
		delete m_pFinal;
		UCursor::GetInstance()->Show();
	}
	m_pSosed->DoRelease(m_pFlashlight);
	m_pFlashlight->Destroy();
}

void UBehRunning::OnTick(float DeltaTime)
{
	if (m_nState == 1)
	{
		for (int32 i = 0; i < m_pSosed->RunningData.KeysData.Num(); i++)
		{
			if (m_pSosed->RunningData.KeysData[i].KeysVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
			{
				m_nIndex = i;
				m_fTime = m_pSosed->RunningData.KeysData[i].KeysTime;
				m_nState = 2;
				break;
			}
		}
	}
	else if (m_nState == 2)
	{
		m_fTime -= DeltaTime;
		if (!(m_fTime > 0.0f && m_pSosed->RunningData.KeysData[m_nIndex].KeysVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation())))
		{
			TeleportTo(m_pSosed->RunningData.KeysData[m_nIndex].KeysPoint);
			Attack();
			m_nState = 3;
		}
	}
	else if (m_nState == 3)
	{
		// the garages counted by the keys data (original bug)
		for (int32 i = 0; i < m_pSosed->RunningData.KeysData.Num(); i++)
		{
			if (m_pSosed->RunningData.GaragesData[i].GarageVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
			{
				m_nIndex = i;
				m_fTime = m_pSosed->RunningData.GaragesData[i].GarageTime;
				m_nState = 4;
				break;
			}
		}
	}
	else if (m_nState == 4)
	{
		m_fTime -= DeltaTime;
		if (!(m_fTime > 0.0f && m_pSosed->RunningData.GaragesData[m_nIndex].GarageVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation())))
		{
			TeleportTo(m_pSosed->RunningData.GaragesData[m_nIndex].GaragePoint);
			Attack();
			m_nState = 6;
		}
	}
	else if (m_nState == 6)
	{
		if (m_pSosed->RunningData.BedVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
		{
			m_fTime = m_pSosed->RunningData.BedTime;
			m_nState = 7;
		}
	}
	else if (m_nState == 7)
	{
		m_fTime -= DeltaTime;
		if (m_fTime <= 0.0f || (m_pHuman->GetState() == 3 && m_pHuman->GetHidePlace() == m_pSosed->RunningData.Bed))
		{
			TeleportTo(m_pSosed->RunningData.BedPoint);
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_pTarget = m_pSosed->RunningData.Bed;
			pMove->m_fYaw = 360.0f;
			m_nState = 9;
		}
	}
	else if (m_nState != 11 && m_nState == 12)
	{
		if (m_pSosed->RunningData.Exit->GetDoorState() == EDoorState::DS_CLOSE)
		{
			m_nState = 13;
		}
	}
	// at the bed (7, 9, 10) the player hidden in it: the music stopped, the fear back
	if (!m_bHidden && m_nState >= 7 && m_nState <= 10 && m_nState != 8)
	{
		if (m_pHuman->GetState() == 3 && m_pHuman->GetHidePlace() == m_pSosed->RunningData.Bed)
		{
			AMusic::FindMusic()->SetTargetMusic(NULL, true);
			m_pHuman->SetFear(true);
			m_bHidden = true;
		}
	}
	if (GetMode() == EBehaviorMode::BM_Attack)
	{
		const bool bFar = (m_pSosed->GetActorLocation() - m_pHuman->GetActorLocation()).Size() >= 200.0f;
		if (m_pSosed->GetCharacterMovement()->MaxWalkSpeed > 400.0f)
		{
			if (bFar)
			{
				m_pSosed->SetSpeed(ESpeedCharacter::WALK);
			}
		}
		else if (!bFar)
		{
			m_pSosed->SetSpeed(ESpeedCharacter::RUN);
		}
	}
	if (m_pHuman->IsDead())
	{
		UInventory* pInventory = UInventory::GetInventory(m_pHuman);
		AFlatActor* pItem = pInventory->Retrieve(NULL);
		if (pItem)
		{
			pItem->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
		}
		for (int32 i = 0; i < 4; i++)
		{
			pItem = pInventory->GetItem(i);
			if (pItem)
			{
				pInventory->RestoreSlot(pItem);
				pItem->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
			}
		}
		m_pHuman->SetHandsState(HS_EMPTY);
		Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->RestoreLevel();
		m_pHuman->SetActorLocation(m_pSosed->RunningData.PlayerStartPoint->GetActorLocation() + FVector(0.0f, 0.0f, m_pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	}
}

// The start matinee over: the view back to the player, the Neighbor at the start point, attacking
void UBehRunning::OnMatineeEnd()
{
	if (m_nState == 0)
	{
		m_nState = 1;
		UFlatStatics::HideMatinee(m_pSosed->RunningData.MatineeCamera, false);
		TeleportTo(m_pSosed->RunningData.StartPoint);
		Attack();
	}
}

void UBehRunning::Attack()
{
	CreateBehavior<UBehAttack>(this)->m_bAlwaysSee = true;
	m_pSosed->SetSpeed(ESpeedCharacter::WALK);
}

void UBehRunning::TeleportTo(AActor* pPoint)
{
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(pPoint);
	Params.AddIgnoredActor(m_pSosed);
	if (GetWorld()->LineTraceSingleByChannel(Hit, pPoint->GetActorLocation(), pPoint->GetActorLocation() - FVector(0.0f, 0.0f, 200.0f), ECC_PhysicsBody, Params))
	{
		m_pSosed->SetActorLocation(FVector(Hit.ImpactPoint.X, Hit.ImpactPoint.Y, Hit.ImpactPoint.Z + m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	}
	else
	{
		m_pSosed->SetActorLocation(pPoint->GetActorLocation());
	}
}

void UBehRunning::OnApplyLockpick(ALockpick* pLockpick, ALock* pLock, bool bSuccess)
{
	if (bSuccess)
	{
		return;
	}
	if (m_pSosed->RunningData.KeysData[m_nIndex].KeysGroup.Find(pLockpick) < 0)
	{
		return;
	}
	if (m_TriedKeys.Find(pLockpick) >= 0)
	{
		return;
	}
	m_TriedKeys.Add(pLockpick);
	if (m_TriedKeys.Num() > 1)
	{
		for (int32 i = 0; i < m_pSosed->RunningData.KeysData[m_nIndex].KeysGroup.Num(); i++)
		{
			if (m_TriedKeys.Find(m_pSosed->RunningData.KeysData[m_nIndex].KeysGroup[i]) < 0)
			{
				m_pSosed->RunningData.KeysData[m_nIndex].KeysGroup[i]->Code = pLock->m_Codes[0];
			}
		}
	}
}
