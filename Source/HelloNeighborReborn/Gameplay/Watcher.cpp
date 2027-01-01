#include "HelloNeighborReborn.h"
#include "Gameplay/Watcher.h"
#include "Gameplay/Human/Human.h"
#include "UMG/Cursor.h"

AWatcher::AWatcher()
{
	PrimaryActorTick.bCanEverTick = true;
	m_pCharacter = NULL;
	MinDistance = 150.0f;
	MaxDistance = 220.0f;
	MaxMoveSpeed = 600.0f;
	MoveAccel = 100.0f;
	MaxRotationSpeed = 360.0f;
	RotationAccel = 180.0f;
	Time = 10.0f;
}

void AWatcher::BeginPlay()
{
	Super::BeginPlay();
	m_fMoveSpeed = 0.0f;
	m_fRotationSpeed = 0.0f;
}

void AWatcher::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 1)
	{
		if (m_pCharacter)
		{
			FVector vLocation = CalcLocation();
			m_fMoveSpeed = FMath::Min(DeltaSeconds * MoveAccel + m_fMoveSpeed, MaxMoveSpeed);
			float fStep = m_fMoveSpeed * DeltaSeconds;
			if ((GetActorLocation() - vLocation).Size() > fStep)
			{
				SetActorLocation(GetActorLocation() + (vLocation - GetActorLocation()).GetSafeNormal() * fStep);
			}
			else
			{
				SetActorLocation(vLocation);
				m_fMoveSpeed = 0.0f;
			}
			SetActorRotation(CalcRotation());
		}
		// over: back to the player (again every tick from then on)
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_pCharacter = NULL;
			GetWorld()->GetFirstPlayerController()->SetViewTarget(AHuman::FindHuman());
			UCursor::GetInstance()->Show();
		}
	}
}

void AWatcher::Pursue(ACharacter* pCharacter)
{
	m_pCharacter = pCharacter;
	// behind the character, 100 away
	FRotator Rotation = pCharacter->GetActorRotation();
	Rotation.Yaw += 180.0f;
	SetActorLocation(m_pCharacter->GetActorLocation() + Rotation.Vector() * 100.0f);
	SetActorRotation(CalcRotation());
	GetWorld()->GetFirstPlayerController()->SetViewTarget(this);
	UCursor::GetInstance()->Hide();
	m_fTimer = Time;
	m_nState = 1;
}

void AWatcher::Pursue2(const FVector& point, ACharacter* pCharacter)
{
	// at the character's head, looking at the point
	SetActorLocation(pCharacter->GetActorLocation() + FVector(0.0f, 0.0f, pCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f));
	SetActorRotation((point - GetActorLocation()).GetSafeNormal().ToOrientationRotator());
	GetWorld()->GetFirstPlayerController()->SetViewTarget(this);
	UCursor::GetInstance()->Hide();
	m_fTimer = Time;
	m_nState = 1;
}

FVector AWatcher::CalcLocation()
{
	FVector vHead = m_pCharacter->GetMesh()->GetBoneLocation(TEXT("DEF-head"));
	FVector vDirection = GetActorLocation() - vHead;
	vDirection.Z = 0.0f;
	vDirection.Normalize();
	float fDistance = FMath::Clamp((vHead - GetActorLocation()).Size2D(), MinDistance, MaxDistance);
	FVector vLocation = vHead + vDirection * fDistance;
	vLocation.Z = m_pCharacter->GetRootComponent()->Bounds.GetBox().Max.Z + 20.0f;
	return vLocation;
}

FRotator AWatcher::CalcRotation()
{
	// (the head is not used)
	FVector vHead = m_pCharacter->GetMesh()->GetBoneLocation(TEXT("DEF-head"));
	return FRotator((m_pCharacter->GetActorLocation() - GetActorLocation()).GetSafeNormal().ToOrientationRotator().Pitch, (m_pCharacter->GetActorLocation() - GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw, 0.0f);
}
