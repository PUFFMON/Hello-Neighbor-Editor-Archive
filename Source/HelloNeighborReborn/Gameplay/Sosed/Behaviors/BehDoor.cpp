#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehDoor.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/BehPushActor.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"

UBehDoor::UBehDoor()
	: m_pDoor(NULL)
	, m_nTries(0)
	, m_fTime(0.0f)
	, m_nKnocks(0)
{
	m_strName = TEXT("BehDoor");
}

bool UBehDoor::IsStoppable()
{
	return false;
}

void UBehDoor::OnStart()
{
	m_pSosed->RotateTo(m_pDoor->GetActorLocation());
	const FVector vLeft = m_pDoor->GetLeftPoint();
	const FVector vRight = m_pDoor->GetRightPoint();
	if ((m_pSosed->GetActorLocation() - vLeft).Size2D() <= (m_pSosed->GetActorLocation() - vRight).Size2D())
	{
		m_vNear = vLeft;
		m_vFar = vRight;
	}
	else
	{
		m_vNear = vRight;
		m_vFar = vLeft;
	}
	const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
	if (!m_pDoor->GetBlockChair())
	{
		StartOpen();
	}
	else if (!bFront)
	{
		// the chair on the other side: he knocks
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pDoor->m_pAnimKnock;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 51;
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->m_SoundDontOpen.Sound, m_pDoor->GetActorLocation());
	}
	else
	{
		CreateBehavior<UBehPushActor>(this)->m_pObject = m_pDoor->GetBlockChair();
		m_nState = 31;
	}
}

void UBehDoor::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehDoor::StartOpen()
{
	m_pSosed->RotateTo(m_pDoor->GetActorLocation());
	if ((m_pSosed->GetActorLocation() - m_vNear).Size2D() > 10.0f)
	{
		UBehMoveDir* pMove = CreateBehavior<UBehMoveDir>(this);
		pMove->m_vLocation = m_vNear;
		pMove->m_fYaw = 360.0f;
		m_nState = 49;
		return;
	}
	const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = bFront ? m_pDoor->m_pAnimFrontOpen : m_pDoor->m_pAnimBackOpen;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	m_nTries++;
	m_nState = 18;
	m_fTime = 0.0f;
}

void UBehDoor::StartClose()
{
	m_pSosed->RotateTo(m_pDoor->GetActorLocation());
	if ((m_pSosed->GetActorLocation() - m_vNear).Size2D() > 10.0f)
	{
		UBehMoveDir* pMove = CreateBehavior<UBehMoveDir>(this);
		pMove->m_vLocation = m_vNear;
		pMove->m_fYaw = 360.0f;
		m_nState = 49;
		return;
	}
	const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = bFront ? m_pDoor->m_pAnimFrontClose : m_pDoor->m_pAnimBackClose;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	m_nState = 25;
	m_fTime = 0.0f;
}

void UBehDoor::WalkThrough()
{
	UBehMoveDir* pMove = CreateBehavior<UBehMoveDir>(this);
	pMove->m_vLocation = m_vFar;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

// Waiting for the door: open: through; closing for over 2 seconds or closed: again (closed on the other side after 2
// tries: he knocks, up to 10 times); opening for over a second: closed back and tried again
void UBehDoor::OnTick(float DeltaTime)
{
	if (m_nState != 2)
	{
		return;
	}
	switch (m_pDoor->GetDoorState())
	{
	case EDoorState::DS_OPEN:
		WalkThrough();
		break;
	case EDoorState::DS_CLOSING:
		m_fTime += DeltaTime;
		if (m_fTime > 2.0f)
		{
			StartOpen();
		}
		break;
	case EDoorState::DS_CLOSE:
	{
		const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
		if (m_nTries > 2 && !bFront)
		{
			if (m_nTries < 10)
			{
				UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
				pAnim->m_pAnimation = m_pDoor->m_pAnimKnock;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				m_nTries++;
				m_fTime = 0.0f;
			}
			else
			{
				m_eExitCode = FAILED_CODE;
			}
			break;
		}
		StartOpen();
		break;
	}
	case EDoorState::DS_OPENING:
		m_fTime += DeltaTime;
		if (m_fTime > 1.0f)
		{
			StartClose();
		}
		break;
	}
}

void UBehDoor::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 4:
		if (m_pSosed->m_eState != ENeighborState::NS_ATTACK)
		{
			// through: the door closed behind him
			m_pSosed->SetActorLocation(FVector(m_vFar.X, m_vFar.Y, m_pSosed->GetActorLocation().Z));
			m_pSosed->RotateTo(m_pDoor->GetActorLocation());
			const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = bFront ? m_pDoor->m_pAnimFrontClose : m_pDoor->m_pAnimBackClose;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 19;
			return;
		}
	case 19:
		m_eExitCode = SUCCESS_CODE;
		return;
	case 25:
	case 31:
	case 49:
		StartOpen();
		return;
	case 51:
	{
		m_nKnocks++;
		const bool bFront = m_pDoor->CheckFront(m_pSosed->GetActorLocation());
		if (!m_pDoor->GetBlockChair() || bFront)
		{
			m_nState = 2;
			return;
		}
		if (m_nKnocks < 3 || m_pDoor->GetDoorState() != EDoorState::DS_OPEN)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pDoor->m_pAnimKnock;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 51;
			return;
		}
	}
	case 18:
		WalkThrough();
		return;
	}
}

bool UBehDoor::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (m_nState == 18)
	{
		if (pAnimation == m_pDoor->m_pAnimFrontOpen || pAnimation == m_pDoor->m_pAnimBackOpen)
		{
			if (m_pDoor->GetDoorState() == EDoorState::DS_CLOSING || m_pDoor->GetDoorState() == EDoorState::DS_CLOSE)
			{
				// the more he tried the harder
				const float fForce = m_nTries > 4 ? (float)(m_nTries - 1) * m_pDoor->GetDefaultForce() : 0.0f;
				m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, fForce);
				if (m_pDoor->IsLock())
				{
					m_eExitCode = FAILED_CODE;
					m_nState = 24;
					return true;
				}
			}
			else
			{
				if (m_pDoor->GetDoorState() != EDoorState::DS_OPENING)
				{
					m_eExitCode = FAILED_CODE;
					return true;
				}
				m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
			}
			m_nState = 2;
		}
		return true;
	}
	if (pAnimation == m_pDoor->m_pAnimFrontClose || pAnimation == m_pDoor->m_pAnimBackClose)
	{
		if ((m_nState == 19 && m_pDoor->GetDoorState() == EDoorState::DS_OPEN) || m_nState == 25)
		{
			m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
		}
	}
	else if (pAnimation == m_pDoor->m_pAnimKnock)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->m_SoundKnock.Sound, m_pDoor->GetActorLocation());
		if (m_nState == 51)
		{
			if (m_nKnocks < 3)
			{
				return true;
			}
			// the third knock throws the chair off, the door flies open
			m_pDoor->SetBlockChair(nullptr);
			m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, m_pDoor->GetDefaultForce() * 20.0f);
		}
		else
		{
			m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, (float)(m_nTries - 1) * m_pDoor->GetDefaultForce());
		}
	}
	return true;
}
