#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Parrot.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Room.h"

AParrot::AParrot()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Static;
}

void AParrot::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_nState = 0;
	m_pHuman = AHuman::FindHuman();
	m_fRoomTime = FMath::FRand() * 0.3f;
	m_fTimer = 0.0f;
	m_bSameRoom = false;
	SkeletalMeshComponent->PlayAnimation(Animations.Idle, false);
}

void AParrot::PlayRandIdle()
{
	int32 nRand = FMath::Rand();
	UAnimationAsset* pAnimation;
	if (nRand % 3 == 0)
	{
		pAnimation = Animations.RandIdle1;
	}
	else if (nRand % 3 == 1)
	{
		pAnimation = Animations.RandIdle2;
	}
	else
	{
		pAnimation = Animations.RandIdle3;
	}
	SkeletalMeshComponent->PlayAnimation(pAnimation, false);
}

void AParrot::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (!m_pHuman)
	{
		return;
	}
	FVector vHead = SkeletalMeshComponent->GetBoneLocation(TEXT("ORG-head"));
	m_fRoomTime += DeltaSeconds;
	if (m_fRoomTime >= 0.3f)
	{
		m_fRoomTime = fmodf(m_fRoomTime, 0.3f);
		m_bSameRoom = ARoom::FindRoom(m_pHuman->GetActorLocation()) == ARoom::FindRoom(vHead);
	}
	if (m_nState == 0)
	{
		if (!SkeletalMeshComponent->IsPlaying())
		{
			if (FMath::Rand() % 4 == 0)
			{
				PlayRandIdle();
			}
			else
			{
				SkeletalMeshComponent->PlayAnimation(Animations.Idle, false);
			}
		}
		if (m_bSameRoom)
		{
			SkeletalMeshComponent->Stop();
			m_nState = 1;
			m_fTimer = 0.0f;
			m_nCroaks = 0;
		}
	}
	else if (m_nState == 1)
	{
		if (!SkeletalMeshComponent->IsPlaying())
		{
			if (FMath::Rand() % 5 == 0)
			{
				PlayRandIdle();
			}
			else
			{
				SkeletalMeshComponent->PlayAnimation(Animations.Seen, false);
			}
		}
		if (!m_pHuman->IsPlayerSee(vHead, this))
		{
			m_fTimer += DeltaSeconds;
			if (m_fTimer >= 0.5f)
			{
				SkeletalMeshComponent->PlayAnimation(Animations.Croaks, false);
				if (m_nCroaks == 0)
				{
					AudioComponent->SetSound(NotSeeSound.Sound);
					AudioComponent->Play();
					PlaySound(NotSeeSound, false, true, m_pHuman->GetActorLocation());
				}
				else if (m_nCroaks == 1)
				{
					AudioComponent->SetSound(NotSeeSound2.Sound);
					AudioComponent->Play();
					PlaySound(NotSeeSound2, false, true, m_pHuman->GetActorLocation());
				}
				else if (m_nCroaks == 2)
				{
					AudioComponent->SetSound(NotSeeSound3.Sound);
					AudioComponent->Play();
				}
				if (m_nCroaks >= 2)
				{
					PlaySound(NotSeeSound3, false, true, m_pHuman->GetActorLocation());
				}
				m_nCroaks++;
				m_fTimer = -0.5f;
			}
		}
		else
		{
			if (m_fTimer < 0.0f)
			{
				m_fTimer += DeltaSeconds;
				if (m_fTimer > 0.0f)
				{
					m_fTimer = 0.0f;
				}
			}
			if (m_nCroaks > 0)
			{
				AudioComponent->Stop();
				SkeletalMeshComponent->Stop();
				m_nCroaks = 0;
			}
		}
		// turns round when the player is behind it
		FVector vToHuman = m_pHuman->GetActorLocation() - vHead;
		vToHuman.Z = 0.0f;
		vToHuman.Normalize();
		FRotator Rotation = SkeletalMeshComponent->GetComponentRotation();
		Rotation.Yaw += 90.0f;
		if (FMath::Abs(acosf(vToHuman | Rotation.Vector()) * 180.0f / PI) > 97.0f)
		{
			FRotator Relative = SkeletalMeshComponent->GetRelativeTransform().Rotator();
			Relative.Yaw += 180.0f;
			SkeletalMeshComponent->SetRelativeRotation(Relative);
		}
		if (!m_bSameRoom)
		{
			m_nState = 0;
			AudioComponent->Stop();
		}
	}
}
