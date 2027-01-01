#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Cockshot.h"
#include "Components/BoxComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"

ACockshot::ACockshot()
{
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	RootComponent = SkeletalMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;
	FlatComponent->OnFlatHit.AddUObject(this, &ACockshot::OnHit);
	PrimaryActorTick.bCanEverTick = true;
	m_nState = 0;
	MoveData.Speed = 100.0f;
	ShowTime = 1.0f;
	HideTime = 0.5f;
	DieTime = 0.1f;
}

void ACockshot::BeginPlay()
{
	AElectric::BeginPlay();
	pButton = NULL;
}

void ACockshot::Tick(float DeltaSeconds)
{
	AElectric::Tick(DeltaSeconds);
	switch (m_nState)
	{
	case 1:
		m_fProgress += DeltaSeconds / ShowTime;
		if (m_fProgress < 1.0f)
		{
			SetActorLocation(FMath::Lerp(m_vStartLocation, GetMovePoint(MoveData.ShowPercent), m_fProgress));
		}
		else if (MoveData.Stays.Num() > 0)
		{
			m_nState = 2;
			m_nStay = 0;
		}
		else
		{
			m_nState = 4;
		}
		break;
	case 2:
	{
		float fStep = DeltaSeconds * MoveData.Speed;
		if ((GetActorLocation() - GetMovePoint(MoveData.Stays[m_nStay].Percent)).Size() <= fStep || MoveData.Speed == 0.0f)
		{
			m_nState = 3;
			m_fTimer = 0.0f;
		}
		else
		{
			FVector vDirection = (GetMovePoint(MoveData.Stays[m_nStay].Percent) - GetActorLocation()).GetSafeNormal();
			SetActorLocation(GetActorLocation() + vDirection * fStep);
		}
		break;
	}
	case 3:
		m_fTimer += DeltaSeconds;
		if (m_fTimer >= MoveData.Stays[m_nStay].Time)
		{
			m_nStay++;
			m_nState = m_nStay < MoveData.Stays.Num() ? 2 : 4;
		}
		break;
	case 4:
	{
		float fStep = MoveData.Speed * DeltaSeconds;
		FVector vTarget = GetMovePoint(MoveData.HidePercent);
		if ((GetActorLocation() - vTarget).Size() <= fStep || MoveData.Speed == 0.0f)
		{
			m_vStartLocation = GetActorLocation();
			m_nState = 5;
			m_fProgress = 0.0f;
		}
		else
		{
			FVector vDirection = (vTarget - GetActorLocation()).GetSafeNormal();
			SetActorLocation(GetActorLocation() + vDirection * fStep);
		}
		break;
	}
	case 5:
		m_fProgress += DeltaSeconds / HideTime;
		if (m_fProgress < 1.0f)
		{
			FVector vTarget = GetMovePoint(MoveData.HidePercent);
			vTarget.Z -= m_fHeight;
			SetActorLocation(FMath::Lerp(m_vStartLocation, vTarget, m_fProgress));
		}
		else
		{
			Destroy();
		}
		break;
	case 6:
		m_fProgress += DeltaSeconds / DieTime;
		if (m_fProgress < 1.0f)
		{
			SetActorRotation(FMath::Lerp(m_rStartRotation, FRotator(0.0f, 0.0f, -90.0f), m_fProgress));
		}
		else
		{
			Destroy();
		}
		break;
	}
}

void ACockshot::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (m_nState != 6 && m_nState != 0 && pOther && pOther->GetClass()->IsChildOf<ABullet>())
	{
		ElectricComponent->SetLight(false);
		ARifleScoreboard* pScoreboard = pButton->m_pScoreboard;
		if (pScoreboard)
		{
			pScoreboard->SetScore(pScoreboard->m_nScore + 1);
		}
	}
}

// The run of a target:
// - Enable: the target finds its button among its connections (the first ARifleButton), takes the button's back zone
//   (MoveData.BackNumber 0: Back1Zone, else Back2Zone) and is placed under the zone's top at ShowPercent of its
//   length, its top middle on the zone's top;
// - state 1: it rises by its own height in ShowTime seconds;
// - states 2 and 3: it moves at MoveData.Speed to each stay (Percent of the zone's length) and waits there (Time);
// - state 4: it moves to HidePercent;
// - state 5: it sinks by its height in HideTime seconds and is destroyed;
// - state 6 (not set by the target itself): it falls back (Roll -90) in DieTime seconds and is destroyed.
// A bullet hitting it while it runs switches it off and adds a point to the button's score board.
// (the check line below matches the original: Cockshot.cpp:154)
void ACockshot::Enable()
{
	if (m_nState == 0)
	{
		for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); i++)
		{
			pButton = Cast<ARifleButton>(ElectricComponent->m_ConnectTo[i]);
			if (pButton)
			{
				break;
			}
		}
		check(pButton != NULL);
		UBoxComponent* pZone = MoveData.BackNumber == 0 ? pButton->Back1Zone : pButton->Back2Zone;
		m_nState = 1;
		m_Box = pZone->Bounds.GetBox();
		m_fProgress = 0.0f;
		// its own bounds relative to its location: its top middle goes to the zone's top
		FBox Box = GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-GetActorLocation());
		FVector vTop = Box.GetCenter();
		vTop.Z = Box.Max.Z;
		SetActorLocation(GetMovePoint(MoveData.ShowPercent) - vTop);
		m_vStartLocation = GetActorLocation();
		m_fHeight = Box.Max.Z - Box.Min.Z;
	}
}
