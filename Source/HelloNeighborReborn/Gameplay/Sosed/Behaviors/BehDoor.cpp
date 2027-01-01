#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehDoor.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"
#include "Animation/AnimSingleNodeInstance.h"

UBehDoor::UBehDoor()
	: m_pDoor(NULL)
	, m_nTries(0)
	, m_fTime(0.0f)
	, m_nKnocks(0)
	, m_bDoorActionApplied(false)
	, m_pDoorAnimation(nullptr)
{
	m_strName = TEXT("BehDoor");
}

bool UBehDoor::IsStoppable()
{
	return false;
}

void UBehDoor::OnStart()
{
	if (!IsValid(m_pDoor) || !m_pDoor->CanNeighborUse())
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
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
	Begin();
}

void UBehDoor::Begin()
{
	const FVector vLocation = m_pSosed->GetActorLocation();
	if ((vLocation - m_vNear).Size2D() > 60.0f)
	{
		UBehMoveDir* pMove = CreateBehavior<UBehMoveDir>(this);
		pMove->m_vLocation = m_vNear;
		pMove->m_fYaw = 360.0f;
		m_nState = 49;
		return;
	}
	m_pSosed->RotateTo((m_vNear + m_vFar) * 0.5f);
	m_bDoorActionApplied = false;
	if (m_pDoor->GetBlockChair() && !m_pDoor->CheckFront(vLocation))
	{
		const FVector vDir = (vLocation - m_vNear).GetSafeNormal();
		const float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
		m_pSosed->SetActorLocation(m_vNear + vDir * fRadius * 1.5f);
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.KnockDoor;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 47;
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->CantOpenSound.Sound, m_pDoor->GetActorLocation());
		return;
	}
	if (m_pDoor->GetDoorState() == EDoorState::DS_OPEN || m_pDoor->GetDoorState() == EDoorState::DS_OPENING)
	{
		WalkThrough();
		return;
	}
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.OpenDoor;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	pAnim->m_bTickParent = true;
	m_pDoorAnimation = pAnim->m_pAnimation;
	m_nTries++;
	m_nState = 15;
	m_fTime = 0.0f;
}

void UBehDoor::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehDoor::StartClose()
{
	m_pSosed->RotateTo((m_vNear + m_vFar) * 0.5f);
	m_bDoorActionApplied = false;
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.CloseDoor;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	pAnim->m_bTickParent = true;
	m_pDoorAnimation = pAnim->m_pAnimation;
	m_nState = 16;
}

void UBehDoor::WalkThrough()
{
	UBehMoveDir* pMove = CreateBehavior<UBehMoveDir>(this);
	pMove->m_vLocation = m_vFar;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

void UBehDoor::OnTick(float DeltaTime)
{
	if (!IsValid(m_pDoor)) { m_eExitCode = FAILED_CODE; return; }
	if (m_nState == 15 || m_nState == 16)
	{
		UpdateDoorAnimationAction();
	}
}

void UBehDoor::ApplyDoorAction(bool bOpen)
{
	if (m_bDoorActionApplied || !IsValid(m_pDoor)) return;
	m_bDoorActionApplied = true;
	if (bOpen)
	{
		if (AChair* pChair = m_pDoor->GetBlockChair())
		{
			m_pDoor->SetBlockChair(nullptr);
			if (UPrimitiveComponent* pPrimitive = pChair->GetPrimitiveComponent())
			{
				pPrimitive->SetSimulatePhysics(true);
			}
		}
		m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, 0.0f);
	}
	else if (m_pDoor->GetDoorState() != EDoorState::DS_CLOSE)
	{
		m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
	}
}

void UBehDoor::UpdateDoorAnimationAction()
{
	if (m_bDoorActionApplied || !m_pDoorAnimation) return;
	UAnimSingleNodeInstance* Instance = m_pSosed->GetMesh()->GetSingleNodeInstance();
	if (!Instance || Instance->GetCurrentAsset() != m_pDoorAnimation || Instance->GetLength() <= 0.0f) return;
	if (Instance->GetCurrentTime() >= Instance->GetLength() * 0.5f)
		ApplyDoorAction(m_nState == 15);
}

void UBehDoor::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 49:
		if (eExitCode != SUCCESS_CODE)
		{
			if ((m_pSosed->GetActorLocation() - m_vNear).Size2D() > 170.0f) { m_eExitCode = FAILED_CODE; return; }
			m_vNear = m_pSosed->GetActorLocation();
		}
		Begin();
		return;
	case 15:
		ApplyDoorAction(true);
		WalkThrough();
		return;
	case 4:
		StartClose();
		return;
	case 16:
		ApplyDoorAction(false);
		m_eExitCode = SUCCESS_CODE;
		return;
	case 47:
	{
		m_nKnocks++;
		if (!m_pDoor->GetBlockChair() || m_pDoor->CheckFront(m_pSosed->GetActorLocation()))
		{
			ApplyDoorAction(true);
			WalkThrough();
			return;
		}
		if (m_nKnocks < 3)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.KnockDoor;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 47;
			return;
		}
		if (AChair* pChair = m_pDoor->GetBlockChair())
		{
			m_pDoor->SetBlockChair(nullptr);
			if (UPrimitiveComponent* pPrimitive = pChair->GetPrimitiveComponent())
			{
				pPrimitive->SetSimulatePhysics(true);
				FVector vDir = (pChair->GetActorLocation() - m_pSosed->GetActorLocation()).GetSafeNormal();
				pPrimitive->AddImpulse(vDir * 1000.0f);
			}
		}
		m_bDoorActionApplied = false;
		ApplyDoorAction(true);
		WalkThrough();
		return;
	}
	}
}

bool UBehDoor::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (!IsValid(m_pDoor))
	{
		return true;
	}
	if (pAnimation == m_pSosed->Animations.OpenDoor)
	{
		if (m_nState == 15)
		{
			ApplyDoorAction(true);
		}
	}
	else if (pAnimation == m_pSosed->Animations.CloseDoor)
	{
		if (m_nState == 16)
		{
			ApplyDoorAction(false);
		}
	}
	else if (pAnimation == m_pSosed->Animations.KnockDoor)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pDoor->KnockSound.Sound, m_pDoor->GetActorLocation());
	}
	return true;
}
