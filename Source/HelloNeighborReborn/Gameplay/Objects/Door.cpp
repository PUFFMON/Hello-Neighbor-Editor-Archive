#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Door.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Navigation/NavArea_Block.h"
#include "Gameplay/Sosed/Navigation/NavArea_Door.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithBucket.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithChair.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ADoor::ADoor()
	: m_eState(EDoorState::DS_CLOSE)
	, m_fDefaultForce(400000.0f)
	, m_pBlockChair(nullptr)
	, m_bLock(false)
	, m_pNavLink(nullptr)
	, m_nCountPass(0)
	, m_pPawn(nullptr)
	, m_fBlockTime(0.0f)
{
	Casing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Casing"));
	RootComponent = Casing;
	// the box: the player entering it (OnBeginOverlap)
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CountPass"));
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	BoxComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnBeginOverlap);
	// the bound: the Neighbor at the door (OnBoundBeginOverlap, OnBoundEndOverlap)
	BoundComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Bound"));
	BoundComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoundComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	BoundComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoundComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnBoundBeginOverlap);
	BoundComponent->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnBoundEndOverlap);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ADoor::OnAction);
	// the two ends of the nav link
	LeftPointLinkProxy = CreateDefaultSubobject<USceneComponent>(TEXT("LeftPointLinkProxy"));
	LeftPointLinkProxy->SetRelativeLocation(FVector(50.0f, 50.0f, -50.0f));
	LeftPointLinkProxy->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	RightPointLinkProxy = CreateDefaultSubobject<USceneComponent>(TEXT("RightPointLinkProxy"));
	RightPointLinkProxy->SetRelativeLocation(FVector(-50.0f, -50.0f, -50.0f));
	RightPointLinkProxy->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	KeyHole = CreateDefaultSubobject<USceneComponent>(TEXT("KeyHole"));
	KeyHole->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();
	m_vDirectionOpen.Normalize();
	m_fCurrentForce = m_fDefaultForce;
	UWorld* pWorld = GetWorld();
	if (pWorld)
	{
		FActorSpawnParameters Params;
		m_pNavLink = pWorld->SpawnActor<ANavLinkProxy>(Params);
		m_pNavLink->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
		m_pNavLink->PointLinks[0].SnapRadius = 40.0f;
		m_pNavLink->PointLinks[0].Direction = ENavLinkDirection::BothWays;
		m_pNavLink->PointLinks[0].Left = LeftPointLinkProxy->RelativeLocation;
		m_pNavLink->PointLinks[0].Right = RightPointLinkProxy->RelativeLocation;
		UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
	}
	// the chair set in the editor
	AChair* pChair = m_pBlockChair;
	m_pBlockChair = nullptr;
	SetBlockChair(pChair);
}

void ADoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_fBlockTime > 0.0f)
	{
		m_fBlockTime -= DeltaSeconds;
		if (m_fBlockTime <= 0.0f)
		{
			m_pNavLink->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
			UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
		}
	}
}

void ADoor::SetBlockChair(AChair* pChair)
{
	if (!pChair)
	{
		if (m_pBlockChair)
		{
			m_pBlockChair->SetDoor(nullptr);
		}
		m_pBlockChair = nullptr;
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
	}
	else
	{
		if (m_eState != EDoorState::DS_CLOSE || m_pBlockChair)
		{
			return;
		}
		m_pBlockChair = pChair;
		pChair->SetDoor(this);
		m_pBlockChair->ResetLocationPoint();
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_DoorWithChair::StaticClass();
	}
	UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
}

void ADoor::SetBucket(ABucket* pBucket)
{
	if (!pBucket)
	{
		if (!m_pBucket)
		{
			m_pBucket = pBucket;
			return;
		}
		m_pBucket->m_pDoor = nullptr;
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
	}
	else
	{
		if (m_pBucket)
		{
			m_pBucket = pBucket;
			return;
		}
		pBucket->m_pDoor = this;
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_DoorWithBucket::StaticClass();
	}
	UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
	m_pBucket = pBucket;
}

ABucket* ADoor::TrySetBucket()
{
	if (!m_pBucket && m_eState == EDoorState::DS_CLOSE)
	{
		ABucket* pBucket = nullptr;
		OnSetBucketOnDoor(pBucket);
		if (pBucket)
		{
			SetBucket(pBucket);
		}
	}
	return m_pBucket;
}

void ADoor::SetBlockTime(float fTime)
{
	m_fBlockTime = fTime;
	if (fTime > 0.0f)
	{
		m_pNavLink->PointLinks[0].AreaClass = UNavArea_Block::StaticClass();
		UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
	}
}

FVector ADoor::GetFrontVector()
{
	return GetActorRotation().RotateVector(m_vDirectionOpen);
}

bool ADoor::CheckFront(const FVector& Location)
{
	return (GetFrontVector() | (Location - GetActorLocation()).GetSafeNormal()) > 0.0f;
}

// A sound at the door when it cannot be opened; else the blueprint
void ADoor::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (m_eState == EDoorState::DS_CLOSE)
	{
		if (m_pBlockChair)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundDontOpen.Sound, GetActorLocation());
			return;
		}
		if (m_bLock)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundDontOpen.Sound, GetActorLocation());
			return;
		}
	}
	m_fCurrentForce = m_fDefaultForce;
	OnEventAction(pActor, pComponent);
}

void ADoor::SetDoorState(EDoorState State, ACharacter* Pawn, float Force)
{
	if (m_eState == State)
	{
		return;
	}
	if (m_pBlockChair || m_bLock)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundDontOpen.Sound, GetActorLocation());
		return;
	}
	m_eState = State;
	m_fCurrentForce = Force >= 1.0f ? Force : m_fDefaultForce;
	OnChangeDoorState(State);
	if (Pawn)
	{
		m_pPawn = Pawn;
	}
	const bool bByHuman = m_pPawn == AHuman::FindHuman();
	switch (m_eState)
	{
	case EDoorState::DS_OPEN:
		if (bByHuman)
		{
			ChangeState(CS_CHANGE2);
		}
		break;
	case EDoorState::DS_CLOSING:
		if (bByHuman)
		{
			ChangeState(CS_CHANGE2);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpenClose.Sound, GetActorLocation());
		break;
	case EDoorState::DS_CLOSE:
		if (bByHuman)
		{
			ChangeState(CS_CHANGE1);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundClutch.Sound, GetActorLocation());
		break;
	case EDoorState::DS_OPENING:
		if (bByHuman)
		{
			ChangeState(CS_CHANGE1);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpenClose.Sound, GetActorLocation());
		break;
	}
	if (m_fBlockTime > 0.0f)
	{
		m_fBlockTime = 0.0f;
		if (m_pNavLink->PointLinks[0].AreaClass == UNavArea_Block::StaticClass())
		{
			m_pNavLink->PointLinks[0].AreaClass = UNavArea_Door::StaticClass();
			UNavigationSystem::UpdateActorInNavOctree(*m_pNavLink);
		}
	}
}

bool ADoor::IsActionComponent(UPrimitiveComponent* pComponent)
{
	bool bResult = true;
	OnIsActionComponent(pComponent, bResult);
	return bResult;
}

// The player through the door: counted; the Neighbor chasing him sets a bucket on it later
void ADoor::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	if (Other && Other == AHuman::FindHuman())
	{
		m_nCountPass++;
		if (m_pSosed && m_pSosed->m_eState == ENeighborState::NS_ATTACK && !m_pSosed->HasScanTask(this))
		{
			FScanResult Result;
			Result.m_pObject = this;
			Result.m_nType = 1;
			m_pSosed->AddScanTask(2, FScanTask(Result, 2, true));
		}
	}
}

// The Neighbor at the door: the player's fear
void ADoor::OnBoundBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	if (Other && Other == m_pSosed)
	{
		AHuman* pHuman = AHuman::FindHuman();
		if (pHuman)
		{
			pHuman->m_FearParams.m_pSosedDoor = this;
		}
	}
}

void ADoor::OnBoundEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Other && Other == m_pSosed)
	{
		AHuman* pHuman = AHuman::FindHuman();
		if (pHuman)
		{
			pHuman->m_FearParams.m_pSosedDoor = nullptr;
		}
	}
}
