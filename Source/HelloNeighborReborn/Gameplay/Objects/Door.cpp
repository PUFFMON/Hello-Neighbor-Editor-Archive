// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Door.h"
#include "Framework/Util.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/NavArea_Block.h"
#include "Gameplay/Sosed/NavArea_Door.h"
#include "Gameplay/Sosed/NavArea_DoorWithBucket.h"
#include "Gameplay/Sosed/NavArea_DoorWithChair.h"

ADoor::ADoor()
{
	m_eState = EDoorState::DS_CLOSE;
	m_fDefaultForce = 400000.0f;
	m_pBlockChair = nullptr;
	m_bLock = false;
	m_pNavLinkProxy = nullptr;
	m_nCountPass = 0;
	m_pActionCharacter = nullptr;
	m_fTimeBlock = 0.0f;

	Casing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Casing"));
	RootComponent = Casing;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CountPass"));
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	BoxComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnBeginOverlap);

	BoundComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Bound"));
	BoundComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoundComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	BoundComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoundComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnBoundBeginOverlap);
	BoundComponent->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnBoundEndOverlap);

	IntersectComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Intersect"));
	IntersectComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	IntersectComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	IntersectComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	IntersectComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnIntersectBeginOverlap);
	IntersectComponent->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnIntersectEndOverlap);

	LeftPointLinkProxy = CreateDefaultSubobject<USceneComponent>(TEXT("LeftPointLinkProxy"));
	LeftPointLinkProxy->SetRelativeLocation(FVector(50.0f, 50.0f, -50.0f));
	LeftPointLinkProxy->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightPointLinkProxy = CreateDefaultSubobject<USceneComponent>(TEXT("RightPointLinkProxy"));
	RightPointLinkProxy->SetRelativeLocation(FVector(-50.0f, -50.0f, -50.0f));
	RightPointLinkProxy->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	KeyHole = CreateDefaultSubobject<USceneComponent>(TEXT("KeyHole"));
	KeyHole->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	TrapPoint = CreateDefaultSubobject<USceneComponent>(TEXT("TrapPoint"));
	TrapPoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();
	m_vDirectionOpen.Normalize();
	m_fCurrentForce = m_fDefaultForce;
	UWorld* const pWorld = GetWorld();
	if (pWorld)
	{
		// the walking link for the neighbor through the doorway
		FActorSpawnParameters SpawnParams;
		m_pNavLinkProxy = pWorld->SpawnActor<ANavLinkProxy>(SpawnParams);
		m_pNavLinkProxy->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Door::StaticClass());
		m_pNavLinkProxy->PointLinks[0].SnapRadius = 40.0f;
		m_pNavLinkProxy->PointLinks[0].Direction = ENavLinkDirection::BothWays;
		m_pNavLinkProxy->PointLinks[0].Left = LeftPointLinkProxy->RelativeLocation;
		m_pNavLinkProxy->PointLinks[0].Right = RightPointLinkProxy->RelativeLocation;
		GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
	}
	AChair* pChair = m_pBlockChair;
	m_pBlockChair = nullptr;
	BlockChair(pChair);
}

void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (m_fTimeBlock > 0.0f)
	{
		m_fTimeBlock -= DeltaTime;
		if (m_fTimeBlock <= 0.0f)
		{
			m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Door::StaticClass());
			GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
		}
	}
}

void ADoor::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Load(pJsonObject);
	int32 nState = 0;
	if (pJsonObject->TryGetNumberField(TEXT("DoorState"), nState) && nState != (int32)m_eState)
	{
		SetForceDoorState((EDoorState)nState, nullptr);
	}
	bool bBucket = false;
	if (pJsonObject->TryGetBoolField(TEXT("Bucket"), bBucket) && m_eState == EDoorState::DS_CLOSE)
	{
		SetBucketOnDoor();
	}
	pJsonObject->TryGetBoolField(TEXT("Lock"), m_bLock);
	pJsonObject->TryGetNumberField(TEXT("CountPass"), m_nCountPass);
}

void ADoor::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Save(pJsonObject);
	pJsonObject->SetNumberField(TEXT("DoorState"), (double)m_eState);
	if (m_pBucket)
	{
		pJsonObject->SetBoolField(TEXT("Bucket"), true);
	}
	pJsonObject->SetBoolField(TEXT("Lock"), m_bLock);
	pJsonObject->SetNumberField(TEXT("CountPass"), (double)m_nCountPass);
}

void ADoor::SetDoorState(EDoorState State, ACharacter* Pawn, float Force)
{
	if (m_eState == State)
	{
		return;
	}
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
	m_eState = State;
	m_fCurrentForce = Force >= 1.0f ? Force : m_fDefaultForce;
	OnChangeDoorState(State);
	if (Pawn)
	{
		m_pActionCharacter = Pawn;
	}
	const bool bHuman = m_pActionCharacter == AHuman::FindHuman();
	switch (m_eState)
	{
	case EDoorState::DS_OPEN:
		if (bHuman)
		{
			ChangeState(EChangeState::CS_CHANGE2);
		}
		break;
	case EDoorState::DS_CLOSING:
		if (bHuman)
		{
			ChangeState(EChangeState::CS_CHANGE2);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpenClose.Sound, GetActorLocation());
		break;
	case EDoorState::DS_CLOSE:
		if (bHuman)
		{
			ChangeState(EChangeState::CS_CHANGE1);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundClutch.Sound, GetActorLocation());
		break;
	case EDoorState::DS_OPENING:
		if (bHuman)
		{
			ChangeState(EChangeState::CS_CHANGE1);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_SoundOpenClose.Sound, GetActorLocation());
		break;
	default:
		break;
	}
	if (m_fTimeBlock > 0.0f)
	{
		m_fTimeBlock = 0.0f;
		if (m_pNavLinkProxy->PointLinks[0].GetAreaClass() == UNavArea_Block::StaticClass())
		{
			m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Door::StaticClass());
			GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
		}
	}
}

void ADoor::SetForceDoorState(EDoorState State, ACharacter* Pawn)
{
	m_eState = State;
	OnForceChangeDoorState(State);
	if (Pawn)
	{
		m_pActionCharacter = Pawn;
	}
}

void ADoor::BlockChair(AChair* pChair)
{
	if (pChair)
	{
		if (m_eState != EDoorState::DS_CLOSE || m_pBlockChair)
		{
			return;
		}
		m_pBlockChair = pChair;
		pChair->SetDoor(this);
		m_pBlockChair->ResetPositionLocationPoint();
		m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_DoorWithChair::StaticClass());
	}
	else
	{
		if (m_pBlockChair)
		{
			m_pBlockChair->SetDoor(nullptr);
		}
		m_pBlockChair = nullptr;
		m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Door::StaticClass());
	}
	GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
}

void ADoor::SetBucket(ABucket* pBucket)
{
	if (pBucket)
	{
		if (!m_pBucket)
		{
			pBucket->SetDoor(this);
			m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_DoorWithBucket::StaticClass());
			GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
		}
	}
	else if (m_pBucket)
	{
		m_pBucket->SetDoor(nullptr);
		m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Door::StaticClass());
		GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
	}
	m_pBucket = pBucket;
}

ABucket* ADoor::SetBucketOnDoor()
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

void ADoor::SetTimeBlock(float fTime)
{
	m_fTimeBlock = fTime;
	if (fTime > 0.0f)
	{
		m_pNavLinkProxy->PointLinks[0].SetAreaClass(UNavArea_Block::StaticClass());
		GetWorld()->GetNavigationSystem()->UpdateActorInNavOctree(*m_pNavLinkProxy);
	}
}

void ADoor::SetLock(bool Lock)
{
	m_bLock = Lock;
}

void ADoor::SetCheckHit(bool bCheckHit)
{
	m_bChechHit = bCheckHit;
}

FVector ADoor::GetWorldDirectionOpen() const
{
	return GetActorRotation().RotateVector(m_vDirectionOpen);
}

bool ADoor::IsOpeningSide(const FVector& vPos) const
{
	const FVector vDirDoor = GetWorldDirectionOpen();
	const FVector vDirObj = (vPos - GetActorLocation()).GetSafeNormal();
	return FVector::DotProduct(vDirDoor, vDirObj) > 0.0f;
}

void ADoor::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	if (!Other || Other != AHuman::FindHuman())
	{
		return;
	}
	++m_nCountPass;
	if (m_pSosed && m_pSosed->GetState() == ENeighborState::NS_ATTACK && !m_pSosed->IsDublicateObject(this))
	{
		// The neighbor will come back and put a bucket on the door the player fled through.
		FScanResult Scan;
		Scan.m_eType = FScanResult::DOOR;
		Scan.m_pObject = this;
		UNeighborTask* Task = new UNeighborTask(Scan);
		Task->m_bResetPatrul = true;
		Task->m_eStatus = UNeighborTask::STATUS_SETBUCKET;
		m_pSosed->InsertTask(EGroupTask::GROUP_BUG_ATTACK_TRAPS, Task);
	}
}

void ADoor::OnBoundBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	if (Other && Other == m_pSosed)
	{
		AHuman* pHuman = AHuman::FindHuman();
		if (pHuman)
		{
			pHuman->m_FearParams.m_pOverlapDoor = this;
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
			pHuman->m_FearParams.m_pOverlapDoor = nullptr;
		}
	}
}

void ADoor::OnIntersectBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	OnBeginIntersect.Broadcast(this, Other);
}

void ADoor::OnIntersectEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnEndIntersect.Broadcast(this, Other);
	// the neighbor closes doors behind him, except while he is chasing
	if (!m_bLock && m_eState != EDoorState::DS_CLOSE && !m_pBlockChair && m_pSosed->GetState() != ENeighborState::NS_ATTACK)
	{
		SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
	}
}

void ADoor::OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent)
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
	OnEventAction(pActionMaker, pSpecialComponent);
}

#if WITH_EDITOR
void ADoor::PreEditChange(UProperty* PropertyThatWillChange)
{
	Super::PreEditChange(PropertyThatWillChange);
}

void ADoor::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
}
#endif
