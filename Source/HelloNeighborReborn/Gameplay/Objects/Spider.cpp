#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Spider.h"
#include "Camera/CameraComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ASpider::ASpider()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ASpider::BeginPlay()
{
	Super::BeginPlay();
	m_nState = 0;
	m_pStand = nullptr;
	m_pHuman = AHuman::FindHuman();
}

void ASpider::CheckDrawer()
{
	m_nState = 1;
	m_pStand = nullptr;
	FBox Box = GetPrimitiveComponent()->Bounds.GetBox();
	FCollisionShape Shape = FCollisionShape::MakeBox(Box.GetExtent());
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, GetPrimitiveComponent()->Bounds.GetBox().GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, Shape, Params);
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		if (Overlaps[i].GetActor())
		{
			AStand* pStand = Cast<AStand>(Overlaps[i].GetActor());
			if (pStand)
			{
				m_nPart--;
				m_nState = 2;
				m_pStand = pStand;
				FlatComponent->SetMode(EFlatMode::FM_Fixed);
				for (int32 j = 0; j < pStand->GetPartsCount(); j++)
				{
					if (pStand->GetPart(j)->OverlapComponent(GetPrimitiveComponent()->Bounds.GetBox().GetCenter(), FRotator::ZeroRotator.Quaternion(), Shape))
					{
						m_nPart = j;
						break;
					}
				}
			}
			break;
		}
	}
}

void ASpider::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 0)
	{
		m_nState = 1;
		CheckDrawer();
	}
	else if (m_nState == 2)
	{
		if (m_pStand)
		{
			// its part (or any part) opened: it jumps at the player when he is near
			bool bOpen = false;
			if (m_nPart >= 0 && (m_pStand->m_eStates[m_nPart] == SPS_OPENING || m_pStand->m_eStates[m_nPart] == SPS_OPEN))
			{
				bOpen = true;
			}
			if (m_nPart < 0)
			{
				for (int32 i = 0; i < m_pStand->GetPartsCount(); i++)
				{
					if (m_pStand->m_eStates[i] == SPS_OPENING || m_pStand->m_eStates[i] == SPS_OPEN)
					{
						bOpen = true;
						break;
					}
				}
			}
			if (bOpen && m_pHuman && FVector::Dist(GetActorLocation(), m_pHuman->GetActorLocation()) < m_pHuman->ActiveDistance)
			{
				PlaySound(AttackSound, true, true, m_pHuman->GetActorLocation());
				m_nState = 3;
				FlatComponent->SetMode(EFlatMode::FM_Hold);
				if (m_pHuman->m_nHideState == 0)
				{
					m_pHuman->m_fHideStateTime = 4.0f;
					m_pHuman->m_nHideState = 6;
				}
			}
		}
	}
	else if (m_nState == 3)
	{
		float fStep = DeltaSeconds * 500.0f;
		FVector Location = GetActorLocation();
		FVector Delta = m_pHuman->Camera->GetComponentLocation() - Location;
		if (Delta.Size() > fStep)
		{
			SetActorLocation(GetActorLocation() + Delta.GetSafeNormal() * fStep);
		}
		else
		{
			// on the player's face: it falls off
			FVector Direction = m_pHuman->Controller->GetControlRotation().Vector();
			float fRadius = m_pHuman->GetCapsuleComponent()->GetScaledCapsuleRadius();
			SetActorLocation(m_pHuman->Camera->GetComponentLocation() + Direction * fRadius * 1.2f);
			m_nState = 1;
			FlatComponent->SetMode(EFlatMode::FM_Free);
			GetPrimitiveComponent()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
		}
	}
}
