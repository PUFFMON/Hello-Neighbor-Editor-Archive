#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Door.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavigationPath.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/PuzzleSchool/Board.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Navigation/NavArea_Door.h"
#include "Gameplay/Sosed/Navigation/NavArea_Block.h"
#include "AI/Navigation/NavAreas/NavArea_Default.h"

static const float GDoorSwingSpeed = 2.0f;

ADoor::ADoor()
	: m_pSosed(nullptr)
	, m_bBySosed(false)
	, m_bUnreachable(false)
	, m_bPathChecked(false)
	, m_fCheckTime(0.0f)
	, m_nCountPass(0)
	, m_fNavDelay(2.0f)
{
	PrimaryActorTick.bCanEverTick = true;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Block);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ADoor::OnAction);
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnBeginOverlap);
	Part1StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part1StaticMeshComponent"));
	Part1StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Part2StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part2StaticMeshComponent"));
	Part2StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	HelperComponent->OnTransformSave.AddUObject(this, &ADoor::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ADoor::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ADoor::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ADoor::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ADoor::OnReadState);
	bFrontal = false;
	bExit = false;
	bCanChairLock = true;
	bKeyHole = false;
	BucketDeltaLocation = FVector::ZeroVector;
	BucketDeltaRotation = FRotator::ZeroRotator;
	DeltaCenterPoint = FVector::ZeroVector;
	ChairDeltaRotation = FRotator::ZeroRotator;
	DirectionOpen = FVector::ZeroVector;
	AnimFrontOpen = AnimFrontClose = AnimBackOpen = AnimBackClose = AnimKnockDoor = nullptr;
	for (int32 i = 0; i < 2; i++)
	{
		m_PartState[i] = 1;
		m_PartBase[i] = FRotator::ZeroRotator;
		m_PartAlpha[i] = 0.0f;
		m_PartCenter[i] = FVector::ZeroVector;
		m_bSavedClosed[0][i] = m_bSavedClosed[1][i] = true;
	}
}

int32 ADoor::GetPartCount() const
{
	const bool b1 = Part1StaticMeshComponent && Part1StaticMeshComponent->StaticMesh;
	const bool b2 = Part2StaticMeshComponent && Part2StaticMeshComponent->StaticMesh;
	return b1 ? (b2 ? 2 : 1) : 0;
}

void ADoor::OpenPart(int32 Index)
{
	if (m_PartState[Index] >= 2)
	{
		return;
	}
	UStaticMeshComponent* pPart = GetPart(Index);
	pPart->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	pPart->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	pPart->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	m_PartState[Index] = 2;
	PlaySound(OpenSound, true, !m_bBySosed, GetActorLocation());
	UpdateNavLinks();
}

void ADoor::ClosePart(int32 Index)
{
	if (m_PartState[Index] < 2)
	{
		return;
	}
	m_PartState[Index] = 0;
	UpdateNavLinks();
	PlaySound(CloseSound, true, !m_bBySosed, GetActorLocation());
}

void ADoor::OpenAll()
{
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		OpenPart(i);
	}
}

void ADoor::SetOpen(int32 Set, bool bInstant)
{
	m_bBySosed = true;
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		UStaticMeshComponent* pPart = GetPart(i);
		pPart->SetMobility(EComponentMobility::Movable);
		pPart->SetSimulatePhysics(false);
		if (!bInstant)
		{
			if (!m_bSavedClosed[Set][i])
			{
				OpenPart(i);
			}
			else
			{
				ClosePart(i);
			}
		}
		else if (!m_bSavedClosed[Set][i])
		{
			FinishOpen(i);
		}
		else
		{
			FinishClose(i);
		}
	}
	m_bBySosed = false;
}

void ADoor::FinishClose(int32 Index)
{
	UStaticMeshComponent* pPart = GetPart(Index);
	pPart->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	pPart->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	pPart->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Block);
	m_PartState[Index] = 1;
	pPart->SetRelativeRotation(m_PartBase[Index]);
	m_PartAlpha[Index] = 0.0f;
	UpdateNavLinks();
}

void ADoor::FinishOpen(int32 Index)
{
	GetPart(Index)->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	GetPart(Index)->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GetPart(Index)->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	m_PartState[Index] = 3;
	GetPart(Index)->SetRelativeRotation(m_PartBase[Index] + GetPartData(Index).DeltaRatation);
	m_PartAlpha[Index] = 1.0f;
	UpdateNavLinks();
}

AChair* ADoor::FindBlockChair() const
{
	for (TActorIterator<AChair> It(GetWorld()); It; ++It)
	{
		if (It->Door == this)
		{
			return *It;
		}
	}
	return nullptr;
}

ALock* ADoor::FindLock() const
{
	for (TActorIterator<ALock> It(GetWorld()); It; ++It)
	{
		if (It->Door == this)
		{
			return *It;
		}
	}
	return nullptr;
}

AActor* ADoor::FindBoard() const
{
	for (TActorIterator<ABoard> It(GetWorld()); It; ++It)
	{
		if (It->Door == this)
		{
			return *It;
		}
	}
	return nullptr;
}

ABucket* ADoor::FindBucket() const
{
	for (TActorIterator<ABucket> It(GetWorld()); It; ++It)
	{
		if (It->Door == this)
		{
			return *It;
		}
	}
	return nullptr;
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();
	m_nCountPass = 0;
	m_fNavDelay = 2.0f;
	m_bPathChecked = false;
	m_fCheckTime = FMath::FRand();
	m_pSosed = nullptr;
	for (TActorIterator<ASosed> It(GetWorld()); It; ++It)
	{
		m_pSosed = *It;
		break;
	}
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		m_PartBase[i] = GetPart(i)->RelativeRotation;
		m_PartCenter[i] = GetPart(i)->Bounds.Origin;
		FinishClose(i);
	}
	for (int32 s = 0; s < 2; s++)
	{
		for (int32 i = 0; i < GetPartCount(); i++)
		{
			m_bSavedClosed[s][i] = m_PartState[i] < 2;
		}
	}
	for (int32 i = 0; i < 2; i++)
	{
		UStaticMeshComponent* pPart = GetPart(i);
		m_PartCenter[i] = pPart && pPart->StaticMesh ? pPart->Bounds.Origin : FVector::ZeroVector;
	}
	DisableDuplicateCinematicCollision();
}

void ADoor::DisableDuplicateCinematicCollision()
{
	if (GetPartCount() != 2) return;
	const FBox DoorBounds = StaticMeshComponent->Bounds.GetBox().ExpandBy(20.0f);
	for (TObjectIterator<USkeletalMeshComponent> It; It; ++It)
	{
		if (It->GetWorld() != GetWorld() || !It->IsRegistered() || !It->SkeletalMesh ||
			It->SkeletalMesh->GetName() != TEXT("double_door_animated") ||
			It->GetCollisionEnabled() == ECollisionEnabled::NoCollision || !DoorBounds.Intersect(It->Bounds.GetBox())) continue;
		It->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		It->SetCanEverAffectNavigation(false);
		UE_LOG(LogTemp, Log, TEXT("Door %s: disabled duplicate cinematic collision on %s"), *GetName(), *GetNameSafe(It->GetOwner()));
	}
}

void ADoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	m_fBlockTime = FMath::Max(0.0f, m_fBlockTime - DeltaSeconds);
	m_fNavRefresh -= DeltaSeconds;
	if (m_fNavRefresh <= 0.0f)
	{
		DisableDuplicateCinematicCollision();
		UpdateNavLinks();
		m_fNavRefresh = 0.25f;
	}
	if (m_fNavDelay >= 0.0f)
	{
		m_fNavDelay -= DeltaSeconds;
		if (m_fNavDelay < 0.0f)
		{
			if (UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem())
			{
				for (ANavLinkProxy* pLink : m_NavLinks)
				{
					if (pLink)
					{
						NavSys->UpdateActorInNavOctree(*pLink);
					}
				}
			}
		}
	}
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		if (m_PartState[i] == 0)
		{
			m_PartAlpha[i] -= DeltaSeconds * GDoorSwingSpeed;
			if (m_PartAlpha[i] > 0.0f)
			{
				const FRotator R = (m_PartBase[i] * (1.0f - m_PartAlpha[i]) + (m_PartBase[i] + GetPartData(i).DeltaRatation) * m_PartAlpha[i]).Clamp();
				GetPart(i)->SetRelativeRotation(R);
			}
			else
			{
				FinishClose(i);
			}
		}
		else if (m_PartState[i] == 2)
		{
			m_PartAlpha[i] += DeltaSeconds * GDoorSwingSpeed;
			if (m_PartAlpha[i] < 1.0f)
			{
				const FRotator R = (m_PartBase[i] * (1.0f - m_PartAlpha[i]) + (m_PartBase[i] + GetPartData(i).DeltaRatation) * m_PartAlpha[i]).Clamp();
				GetPart(i)->SetRelativeRotation(R);
			}
			else
			{
				FinishOpen(i);
			}
		}
	}
	if (IsValid(m_pSosed) && m_pSosed->GetState() != ENeighborState::NS_ATTACK)
	{
		m_fCheckTime -= DeltaSeconds;
		if (m_fCheckTime <= 0.0f)
		{
			m_fCheckTime = FMath::Fmod(m_fCheckTime, 1.0f) + 1.0f;
			m_bPathChecked = false;
			UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem();
			const FVector vDoor = StaticMeshComponent->Bounds.Origin - FVector(0.0f, 0.0f, StaticMeshComponent->Bounds.BoxExtent.Z);
			UNavigationPath* Path = NavSys ? NavSys->FindPathToLocationSynchronously(GetWorld(), m_pSosed->GetActorLocation(), vDoor, m_pSosed) : nullptr;
			m_bPathChecked = !Path || !Path->IsValid() || Path->PathPoints.Num() == 0 || FVector::Dist(Path->PathPoints.Last(), vDoor) > 100.0f;
		}
	}
	const bool bUnreachable = m_bPathChecked || (m_pSosed && (m_pSosed->GetState() == ENeighborState::NS_HUNT || m_pSosed->GetState() == ENeighborState::NS_ATTACK));
	if (bUnreachable != m_bUnreachable)
	{
		m_bUnreachable = bUnreachable;
		UpdateNavLinks();
	}
}

void ADoor::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	m_bBySosed = pActor && pActor->IsA(ASosed::StaticClass());
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		if (pComponent != GetPart(i))
		{
			continue;
		}
		if (m_PartState[i] < 2)
		{
			if (!IsBlocked() && !FindBlockChair())
			{
				OpenPart(i);
				if (AHuman* pHuman = Cast<AHuman>(pActor))
				{
					if (ABucket* pBucket = FindBucket())
					{
						pBucket->Fall(pHuman);
					}
				}
			}
			else
			{
				PlaySound(CantOpenSound, true, !m_bBySosed, GetActorLocation());
			}
		}
		else
		{
			ClosePart(i);
		}
		break;
	}
	m_bBySosed = false;
}

void ADoor::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	if (Other && Other == UGameplayStatics::GetPlayerPawn(this, 0))
	{
		m_nCountPass++;
	}
}

void ADoor::DestroyNavLinks()
{
	for (ANavLinkProxy* pLink : m_NavLinks)
	{
		if (IsValid(pLink))
		{
			pLink->Destroy();
		}
	}
	m_NavLinks.Empty();
}

void ADoor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	DestroyNavLinks();
	m_pSosed = nullptr;
	Super::EndPlay(EndPlayReason);
}

void ADoor::SetBlockChair(AChair* pChair)
{
	if (!pChair)
	{
		if (AChair* PreviousChair = FindBlockChair()) PreviousChair->SetDoor(nullptr);
	}
	else if (pChair->Door != this)
	{
		pChair->SetDoor(this);
	}
	UpdateNavLinks();
}

FVector ADoor::GetPassagePoint(float Side) const
{
	FVector Center = GetActorLocation();
	if (GetPartCount() > 0) Center = m_PartCenter[0];
	if (GetPartCount() > 1) Center = (Center + m_PartCenter[1]) * 0.5f;
	FVector Direction = GetActorTransform().TransformVectorNoScale(DirectionOpen).GetSafeNormal2D();
	if (Direction.IsNearlyZero()) Direction = GetActorRightVector();
	return Center + Direction * (100.0f * Side);
}

void ADoor::UpdateNavLinks()
{
	if (!GetWorld() || !GetWorld()->IsGameWorld() || !HasActorBegunPlay())
	{
		return;
	}
	if (!CanNeighborUse())
	{
		DestroyNavLinks();
		return;
	}
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		UClass* Area = m_fBlockTime > 0.0f ? UNavArea_Block::StaticClass() :
			(m_PartState[i] >= 2 ? UNavArea_Default::StaticClass() : UNavArea_Door::StaticClass());
		if (m_NavLinks.IsValidIndex(i) && IsValid(m_NavLinks[i]))
		{
			ANavLinkProxy* Link = m_NavLinks[i];
			if (Link->PointLinks[0].AreaClass != Area)
			{
				Link->PointLinks[0].AreaClass = Area;
				if (UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem()) NavSys->UpdateActorInNavOctree(*Link);
			}
			continue;
		}
		FActorSpawnParameters Params;
		Params.Owner = this;
		ANavLinkProxy* pLink = GetWorld()->SpawnActor<ANavLinkProxy>(Params);
		if (!pLink)
		{
			continue;
		}
		pLink->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepWorldTransform);
		const FBox Box = GetPart(i)->Bounds.GetBox();
		pLink->SetActorLocation(FVector(m_PartCenter[i].X, m_PartCenter[i].Y, Box.Min.Z + 15.0f));
		pLink->SetActorRotation(GetActorRotation());
		FVector Direction = DirectionOpen.GetSafeNormal2D();
		if (Direction.IsNearlyZero()) Direction = FVector(0.0f, 1.0f, 0.0f);
		pLink->PointLinks[0].Left = -Direction * 100.0f;
		pLink->PointLinks[0].Right = Direction * 100.0f;
		pLink->PointLinks[0].AreaClass = Area;
		pLink->PointLinks[0].Direction = ENavLinkDirection::BothWays;
		if (UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem())
		{
			NavSys->UpdateActorInNavOctree(*pLink);
		}
		m_NavLinks.Add(pLink);
	}
}

EDoorState ADoor::GetDoorState() const
{
	switch (m_PartState[0])
	{
	case 0: return EDoorState::DS_CLOSING;
	case 2: return EDoorState::DS_OPENING;
	case 3: return EDoorState::DS_OPEN;
	default: return EDoorState::DS_CLOSE;
	}
}

void ADoor::SetDoorState(EDoorState State, ACharacter* Pawn, float Force)
{
	if ((State == EDoorState::DS_OPEN || State == EDoorState::DS_OPENING) && (IsBlocked() || FindBlockChair())) return;
	m_bBySosed = Pawn && Pawn->IsA(ASosed::StaticClass());
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		if (State == EDoorState::DS_OPEN || State == EDoorState::DS_OPENING)
		{
			OpenPart(i);
		}
		else
		{
			ClosePart(i);
		}
	}
	m_bBySosed = false;
}

FVector ADoor::GetFrontVector()
{
	return GetActorTransform().TransformVectorNoScale(DirectionOpen.GetSafeNormal());
}

bool ADoor::CheckFront(const FVector& Location)
{
	return FVector::DotProduct(Location - GetActorLocation(), GetFrontVector()) > 0.0f;
}

void ADoor::OnTransformSave(int32 Index)
{
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		m_bSavedClosed[Index][i] = m_PartState[i] < 2;
	}
}

void ADoor::OnTransformCheck(int32 Index, bool* pResult)
{
	if (!*pResult)
	{
		return;
	}
	for (int32 i = 0; i < GetPartCount(); i++)
	{
		*pResult = m_bSavedClosed[Index][i] == (m_PartState[i] < 2);
		if (!*pResult)
		{
			return;
		}
	}
}

void ADoor::OnWriteState(FArchive& Ar)
{
	for (int32 s = 0; s < 2; s++)
	{
		for (int32 i = 0; i < 2; i++)
		{
			uint32 b = m_bSavedClosed[s][i] ? 1 : 0;
			Ar << b;
			m_bSavedClosed[s][i] = b != 0;
		}
	}
}

void ADoor::OnReadState(FArchive& Ar)
{
	OnWriteState(Ar);
}
