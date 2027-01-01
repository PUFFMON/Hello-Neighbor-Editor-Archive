// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Watcher.h"
#include "UMG/Cursor.h"
#include "Gameplay/Human/Human.h"

AWatcher::AWatcher()
{
	PrimaryActorTick.bCanEverTick = true;
	state = ES_NONE;
	pCharacter = nullptr;
	MinDistance = 150.0f;
	MaxDistance = 220.0f;
	MaxMoveSpeed = 600.0f;
	MoveAccel = 100.0f;
	MaxRotationSpeed = 360.0f;
	RotationAccel = 180.0f;
	Time = 10.0f;
	curMoveSpeed = 0.0f;
	curRotationSpeed = 0.0f;
	timer = 0.0f;
}

void AWatcher::BeginPlay()
{
	Super::BeginPlay();
	curMoveSpeed = 0.0f;
}

void AWatcher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state != ES_WATCH)
	{
		return;
	}
	if (pCharacter)
	{
		const FVector targetLocation = CalcTargetLocation();
		curMoveSpeed = FMath::Min(curMoveSpeed + MoveAccel * DeltaTime, MaxMoveSpeed);
		const float localSpeed = curMoveSpeed * DeltaTime;
		const FVector Delta = targetLocation - GetActorLocation();
		if (Delta.Size() <= localSpeed)
		{
			SetActorLocation(targetLocation);
			curMoveSpeed = 0.0f;
		}
		else
		{
			SetActorLocation(GetActorLocation() + Delta.GetSafeNormal() * localSpeed);
		}
		SetActorRotation(CalcTargetRotation());
	}
	timer -= DeltaTime;
	if (timer <= 0.0f)
	{
		pCharacter = nullptr;
		FViewTargetTransitionParams Params;
		GetWorld()->GetFirstPlayerController()->SetViewTarget(AHuman::FindHuman(), Params);
		if (UCursor* pCursor = UCursor::GetInstance())
		{
			pCursor->Show();
		}
	}
}

void AWatcher::Pursue2(const FVector& point, ACharacter* _pCharacter)
{
	FVector Location = _pCharacter->GetActorLocation();
	Location.Z += _pCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f;
	SetActorLocation(Location);
	SetActorRotation((point - Location).GetSafeNormal().Rotation());
	pCharacter = nullptr;
	GetWorld()->GetFirstPlayerController()->SetViewTarget(this);
	if (UCursor* pCursor = UCursor::GetInstance())
	{
		pCursor->Hide();
	}
	timer = Time;
	state = ES_WATCH;
}

void AWatcher::Pursue(ACharacter* _pCharacter)
{
	pCharacter = _pCharacter;
	FRotator Rotation = pCharacter->GetActorRotation();
	Rotation.Yaw += 180.0f;
	SetActorLocation(pCharacter->GetActorLocation() + Rotation.Vector() * 100.0f);
	SetActorRotation(CalcTargetRotation());
	GetWorld()->GetFirstPlayerController()->SetViewTarget(this);
	if (UCursor* pCursor = UCursor::GetInstance())
	{
		pCursor->Hide();
	}
	timer = Time;
	state = ES_WATCH;
}

FRotator AWatcher::CalcTargetRotation()
{
	const FVector headLocation = pCharacter->GetMesh()->GetBoneLocation(TEXT("DEF-head"));
	FRotator Rotation = (headLocation - GetActorLocation()).GetSafeNormal().Rotation();
	Rotation.Roll = 0.0f;
	return Rotation;
}

FVector AWatcher::CalcTargetLocation()
{
	const FVector headLocation = pCharacter->GetMesh()->GetBoneLocation(TEXT("DEF-head"));
	const FVector dir = GetActorLocation() - headLocation;
	FVector Location = headLocation + dir.GetSafeNormal2D() * FMath::Clamp(dir.Size2D(), MinDistance, MaxDistance);
	Location.Z = pCharacter->GetRootComponent()->Bounds.Origin.Z + pCharacter->GetRootComponent()->Bounds.BoxExtent.Z + 20.0f;
	return Location;
}
