#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehJerks::UBehJerks()
	: m_fTime(20.0f)
{
	m_strName = TEXT("BehJerks");
}

void UBehJerks::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehJerks::OnStart()
{
	FVector vPlace;
	bool Found = false;
	const FVector Start = m_pSosed->GetActorLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed);
	const float HalfHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FCollisionShape Shape = FCollisionShape::MakeCapsule(m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() + 15.0f, HalfHeight);
	for (int32 Index = 0; Index < 25; ++Index)
	{
		const float Angle = FMath::DegreesToRadians((Index - 1) * 30.0f);
		const float Radius = Index == 0 ? 0.0f : (Index <= 12 ? 150.0f : 300.0f);
		const FVector Candidate = Start + FVector(FMath::Sin(Angle), FMath::Cos(Angle), 0.0f) * Radius;
		if (!m_pSosed->ProjectPoint(Candidate, vPlace) ||
			FMath::Abs(vPlace.Z + HalfHeight - Start.Z) > m_pSosed->GetCharacterMovement()->MaxStepHeight ||
			!m_pSosed->CanReachTaskLocation(vPlace)) continue;
		const FVector Center = vPlace + FVector(0.0f, 0.0f, HalfHeight + 3.0f);
		if (GetWorld()->OverlapBlockingTestByChannel(Center, FQuat::Identity,
			m_pSosed->GetCapsuleComponent()->GetCollisionObjectType(), Shape, Params)) continue;
		Found = true; break;
	}
	if (!Found) { m_eExitCode = FAILED_CODE; return; }
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_vLocation = vPlace;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

void UBehJerks::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehJerks::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 4)
	{
		if (eExitCode == SUCCESS_CODE)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.Training2 ? m_pSosed->Animations.Training2 : m_pSosed->Animations.Training1;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			m_nState = 20;
			return;
		}
		m_eExitCode = FAILED_CODE;
	}
	else if (m_nState == 20)
	{
		if (m_fTime <= 0.0f)
		{
			m_nState = 21;
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		if (FMath::RandHelper(2) != 1)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.Training2 ? m_pSosed->Animations.Training2 : m_pSosed->Animations.Training1;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.Training1 ? m_pSosed->Animations.Training1 : m_pSosed->Animations.Training2;
		pAnim->m_nCount = 3;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
	}
}
