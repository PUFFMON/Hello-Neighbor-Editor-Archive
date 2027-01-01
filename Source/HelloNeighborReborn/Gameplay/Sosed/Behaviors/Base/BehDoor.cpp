// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehDoor.h"
#include "Framework/Util.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehPushActor.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"

UBehDoor::UBehDoor()
{
	m_pDoor = nullptr;
	m_nCountOpening = 0;
	m_bMoveToNextPoint = false;
	SetDebugName(TEXT("BehDoor"));
}

bool UBehDoor::IsSelfInterruptable()
{
	return false;
}

void UBehDoor::Initialize(ADoor* pDoor)
{
	m_pDoor = pDoor;
}

void UBehDoor::OnStart()
{
	m_pSosed->RotationToPoint(m_pDoor->GetActorLocation());
	const FVector vLeft = m_pDoor->GetPosLeftPointLink();
	const FVector vRight = m_pDoor->GetPosRightPointLink();
	if ((m_pSosed->GetActorLocation() - vLeft).Size2D() <= (m_pSosed->GetActorLocation() - vRight).Size2D())
	{
		m_vStartPoint = vLeft;
		m_vEndPoint = vRight;
	}
	else
	{
		m_vStartPoint = vRight;
		m_vEndPoint = vLeft;
	}
	if (m_pDoor->IsBlockChair())
	{
		if (m_pDoor->IsOpeningSide(m_pSosed->GetActorLocation()))
		{
			CreateBehavior<UBehPushActor>(this)->Initialize(m_pDoor->GetBlockChair());
			SetState(EBehaviorState::BS_ACTION);
		}
		else
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pDoor->m_pAnimKnock, 1, false);
			SetState(EBehaviorState::BS_KNOCK_DO);
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->m_SoundDontOpen.Sound, m_pDoor->GetActorLocation());
		}
	}
	else if (m_pDoor->IsOpen())
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else
	{
		OpenDoor();
	}
}

void UBehDoor::OnDestroy()
{
	m_pSosed->ResetAnims();
}

void UBehDoor::OpenDoor()
{
	m_pSosed->RotationToPoint(m_pDoor->GetActorLocation());
	const FVector vLocation = m_pSosed->GetActorLocation();
	if ((vLocation - m_vStartPoint).Size2D() > 20.0f)
	{
		CreateBehavior<UBehMoveDir>(this)->Initialize(m_vStartPoint);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
		return;
	}
	m_pSosed->SetActorLocation(FVector(m_vStartPoint.X, m_vStartPoint.Y, vLocation.Z));
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	if (m_pDoor->IsOpeningSide(m_pSosed->GetActorLocation()))
	{
		pAnim->FastInit(m_pDoor->m_pAnimFrontOpen, 1, true);
	}
	else
	{
		pAnim->FastInit(m_pDoor->m_pAnimBackOpen, 1, true);
	}
	m_nCountOpening++;
	SetState(EBehaviorState::BS_OPEN);
	m_fTimerWaiting = 0.0f;
}

void UBehDoor::CloseDoor()
{
	m_pSosed->RotationToPoint(m_pDoor->GetActorLocation());
	const FVector vLocation = m_pSosed->GetActorLocation();
	if ((vLocation - m_vStartPoint).Size2D() > 20.0f)
	{
		CreateBehavior<UBehMoveDir>(this)->Initialize(m_vStartPoint);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
		return;
	}
	m_pSosed->SetActorLocation(FVector(m_vStartPoint.X, m_vStartPoint.Y, vLocation.Z));
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	if (m_pDoor->IsOpeningSide(m_pSosed->GetActorLocation()))
	{
		pAnim->FastInit(m_pDoor->m_pAnimFrontClose, 1, true);
	}
	else
	{
		pAnim->FastInit(m_pDoor->m_pAnimBackClose, 1, true);
	}
	SetState(EBehaviorState::BS_RETURN);
	m_fTimerWaiting = 0.0f;
}

void UBehDoor::OnTick(float DeltaTime)
{
	if (m_eState != EBehaviorState::BS_WAIT)
	{
		return;
	}
	switch (m_pDoor->GetDoorState())
	{
	case EDoorState::DS_OPEN:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	case EDoorState::DS_CLOSING:
		m_fTimerWaiting += DeltaTime;
		if (m_fTimerWaiting > 2.0f)
		{
			OpenDoor();
		}
		break;
	case EDoorState::DS_CLOSE:
		if (m_nCountOpening >= 3 && !m_pDoor->IsOpeningSide(m_pSosed->GetActorLocation()))
		{
			if (m_nCountOpening < 10)
			{
				CreateBehavior<UBehAnim>(this)->FastInit(m_pDoor->m_pAnimKnock, 1, true);
				m_nCountOpening++;
				m_fTimerWaiting = 0.0f;
			}
			else
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
			}
		}
		else
		{
			OpenDoor();
		}
		break;
	case EDoorState::DS_OPENING:
		m_fTimerWaiting += DeltaTime;
		if (m_fTimerWaiting > 1.0f)
		{
			CloseDoor();
		}
		break;
	}
}

void UBehDoor::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_OPEN:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	case EBehaviorState::BS_RETURN:
	case EBehaviorState::BS_ACTION:
	case EBehaviorState::BS_MOVE_TO_POINT:
		OpenDoor();
		break;
	case EBehaviorState::BS_KNOCK_DO:
	{
		count++;
		const bool bFront = m_pDoor->IsOpeningSide(m_pSosed->GetActorLocation());
		if (m_pDoor->IsBlockChair() && !bFront)
		{
			if (count > 2 && m_pDoor->IsOpen())
			{
				Finish(EBehaviorExitCode::CODE_OK);
			}
			else
			{
				CreateBehavior<UBehAnim>(this)->FastInit(m_pDoor->m_pAnimKnock, 1, false);
				SetState(EBehaviorState::BS_KNOCK_DO);
			}
		}
		else
		{
			SetState(EBehaviorState::BS_WAIT);
		}
		break;
	}
	default:
		break;
	}
}

bool UBehDoor::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (m_eState == EBehaviorState::BS_OPEN)
	{
		if (pAnimation == m_pDoor->m_pAnimFrontOpen || pAnimation == m_pDoor->m_pAnimBackOpen)
		{
			switch (m_pDoor->GetDoorState())
			{
			case EDoorState::DS_CLOSING:
			case EDoorState::DS_CLOSE:
				m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, m_nCountOpening < 5 ? 0.0f : FMath::Min<uint32>(m_nCountOpening - 1, 7) * m_pDoor->GetDefaultForce());
				if (m_pDoor->IsLock())
				{
					Finish(EBehaviorExitCode::CODE_FAILED);
					SetState(EBehaviorState::BS_END);
				}
				else
				{
					SetState(EBehaviorState::BS_WAIT);
				}
				break;
			case EDoorState::DS_OPENING:
				m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
				SetState(EBehaviorState::BS_WAIT);
				break;
			default:
				Finish(EBehaviorExitCode::CODE_FAILED);
				break;
			}
		}
	}
	else if (pAnimation == m_pDoor->m_pAnimFrontClose || pAnimation == m_pDoor->m_pAnimBackClose)
	{
		if (m_eState == EBehaviorState::BS_RETURN)
		{
			m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
		}
	}
	else if (pAnimation == m_pDoor->m_pAnimKnock)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->m_SoundKnock.Sound, m_pDoor->GetActorLocation());
		if (m_eState == EBehaviorState::BS_KNOCK_DO)
		{
			if (count > 2)
			{
				// breaks the chair away
				m_pDoor->BlockChair(nullptr);
				m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, m_pDoor->GetDefaultForce() * 20.0f);
			}
		}
		else
		{
			m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, FMath::Min<uint32>(m_nCountOpening - 1, 7) * m_pDoor->GetDefaultForce());
		}
	}
	return true;
}
