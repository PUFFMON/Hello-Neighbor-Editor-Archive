// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Rifle.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Bullet.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ARifle::ARifle()
{
	MaxBullets = 5;
	ShotDelay = 1.0f;
	m_fTimerShot = 1.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	BulletPos = CreateDefaultSubobject<USceneComponent>(TEXT("BulletPos"));
	BulletPos->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &ARifle::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ARifle::BeginPlay()
{
	Super::BeginPlay();
	m_fTimerShot = ShotDelay;
	m_Bullets.SetNumZeroed(MaxBullets);
}

void ARifle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	m_fTimerShot -= DeltaTime;
}

bool ARifle::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pApplyMaker);
	if (!pHuman || m_fTimerShot >= 0.0f)
	{
		return false;
	}
	m_fTimerShot = ShotDelay;
	const int32 nIndex = m_Bullets.Find(nullptr);
	ABullet* pBullet = nullptr;
	if (nIndex != INDEX_NONE)
	{
		pBullet = GetWorld()->SpawnActor<ABullet>(BulletClass);
		if (pBullet)
		{
			pBullet->LoadPost();
			m_Bullets[nIndex] = pBullet;
		}
	}
	else
	{
		// Uses the oldest bullet that lies free again.
		for (int32 i = 0; i < m_Bullets.Num(); ++i)
		{
			if (m_Bullets[i]->FlatComponent->Mode == EFlatMode::FM_Free)
			{
				pBullet = m_Bullets[i];
				m_Bullets.RemoveAt(i);
				m_Bullets.Add(pBullet);
				break;
			}
		}
	}
	if (!pBullet)
	{
		return false;
	}
	const FVector eyeLoc = pHuman->GetCameraPosition();
	const FVector eyeDir = pHuman->GetCameraRotation().Vector();
	pBullet->SetActorLocation(BulletPos->GetComponentLocation(), false, nullptr, ETeleportType::TeleportPhysics);
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	params.AddIgnoredActor(pHuman);
	params.AddIgnoredActor(pBullet);
	FHitResult hit;
	FVector Direction = eyeDir;
	if (GetWorld()->LineTraceSingleByChannel(hit, eyeLoc, eyeLoc + eyeDir * 2000.0f, ECC_PhysicsBody, params))
	{
		Direction = (hit.ImpactPoint - pBullet->GetActorLocation()).GetSafeNormal();
	}
	pBullet->GetPrimitiveComponent()->GetBodyInstance()->SetLinearVelocity(Direction * 1500.0f, false);
	pBullet->exData.m_pThrowCharacter = pHuman;
	PlaySound(ShotSound, true, true);
	// Always false: true would mean that the rifle is used up, and it would leave the hand.
	return false;
}
