#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehJump.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehJump::UBehJump()
{
	m_strName = TEXT("BehJump");
}

UBehJump* UBehJump::FastInit(const FVector& tgrLocation)
{
	m_vLocation = tgrLocation;
	return this;
}

bool UBehJump::IsStoppable()
{
	return false;
}

void UBehJump::OnReturn(EExitCode eExitCode)
{
	if (m_nState == 19)
	{
		// the start animation played: the loop until the landing
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.JumpLoop;
		pAnim->m_nCount = -1;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
		m_nState = 4;
	}
}

void UBehJump::OnStart()
{
	// the floor below the location
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed);
	FVector vEnd(m_vLocation.X, m_vLocation.Y, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.5f + m_vLocation.Z);
	FVector vStart(m_vLocation.X, m_vLocation.Y, m_vLocation.Z + 10.0f);
	if (m_pSosed->GetWorld()->LineTraceSingleByChannel(Hit, vStart, vEnd, ECC_PhysicsBody, Params))
	{
		m_vLocation = FVector(Hit.ImpactPoint.X, Hit.ImpactPoint.Y, Hit.ImpactPoint.Z + m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	}
	m_pSosed->SetAngle((m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
	m_fHeight = 100.0f;
	m_nState = 19;
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.JumpStart;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	pAnim->m_bTickParent = true;
	// up m_fHeight, then down to the location (none when it is higher: up to it)
	float fFallTime;
	float fFall = m_pSosed->GetActorLocation().Z + m_fHeight - m_vLocation.Z;
	if (fFall <= 0.0f)
	{
		fFallTime = 0.0f;
		m_fHeight = m_vLocation.Z - m_pSosed->GetActorLocation().Z;
	}
	else
	{
		fFallTime = FMath::Sqrt(fFall * -2.0f / m_pSosed->GetWorld()->GetGravityZ());
	}
	float fRiseTime = FMath::Sqrt(m_fHeight * -2.0f / m_pSosed->GetWorld()->GetGravityZ());
	m_fDuration = fRiseTime + fFallTime;
	m_fSpeedZ = -(m_pSosed->GetWorld()->GetGravityZ() * fRiseTime);
	m_fSpeed = (m_vLocation - m_pSosed->GetActorLocation()).Size2D() * (1.0f / m_fDuration);
	m_fTime = 0.0f;
	m_vStart = m_pSosed->GetActorLocation();
	m_vDirection = (m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal2D();
}

void UBehJump::OnTick(float DeltaTime)
{
	m_fTime += DeltaTime;
	if (m_nState == 4 && m_fDuration - 0.1f <= m_fTime)
	{
		m_nState = 21;
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.JumpEnd;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = true;
	}
	if (m_fTime < m_fDuration)
	{
		FVector vLocation(m_fSpeed * m_vDirection.X * m_fTime + m_vStart.X, m_fSpeed * m_vDirection.Y * m_fTime + m_vStart.Y,
			(m_fTime * m_fSpeedZ + m_vStart.Z) - m_fTime * m_pSosed->GetWorld()->GetGravityZ() * -0.5f * m_fTime);
		m_pSosed->SetActorLocation(vLocation);
	}
	else
	{
		m_pSosed->SetActorLocation(m_vLocation);
		m_eExitCode = SUCCESS_CODE;
	}
	// the window glass he flies through breaks
	TArray<FOverlapResult> Overlaps;
	FRotator rSosed = m_pSosed->GetActorRotation();
	FVector vSosed = m_pSosed->GetActorLocation();
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, vSosed, rSosed.Quaternion(), ECC_GameTraceChannel2, m_pSosed->GetCapsuleComponent()->GetCollisionShape(), FCollisionQueryParams::DefaultQueryParam);
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		if (Overlaps[i].GetActor())
		{
			AWindow* pWindow = Cast<AWindow>(Overlaps[i].GetActor());
			if (pWindow)
			{
				int32 nGlass;
				if (Overlaps[i].Component == pWindow->GlassMeshComponent1 && !pWindow->bCrashed1)
				{
					nGlass = 0;
				}
				else if (Overlaps[i].Component == pWindow->GlassMeshComponent2 && !pWindow->bCrashed2)
				{
					nGlass = 1;
				}
				else if (Overlaps[i].Component == pWindow->GlassMeshComponent3 && !pWindow->bCrashed3)
				{
					nGlass = 2;
				}
				else
				{
					continue;
				}
				pWindow->SetCrashed(nGlass, true, true);
			}
		}
	}
}
