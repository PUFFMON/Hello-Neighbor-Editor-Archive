#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Window.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Components/DestructibleComponent.h"
#include "PhysicsEngine/DestructibleActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Room.h"
#include "Gameplay/Sosed/Navigation/NavArea_WindowLong.h"
#include "Gameplay/Sosed/Sosed.h"

AWindow::AWindow()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	BoardMeshComponent1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent1"));
	BoardMeshComponent1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoardMeshComponent1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent1->SetVisibility(false);
	BoardMeshComponent2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent2"));
	BoardMeshComponent2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoardMeshComponent2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent2->SetVisibility(false);
	BoardMeshComponent3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMeshComponent3"));
	BoardMeshComponent3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoardMeshComponent3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoardMeshComponent3->SetVisibility(false);
	GlassMeshComponent1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent1"));
	GlassMeshComponent1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	GlassMeshComponent1->SetCanEverAffectNavigation(false);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_GameTraceChannel4, ECR_Ignore);
	GlassMeshComponent1->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	GlassMeshComponent2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent2"));
	GlassMeshComponent2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	GlassMeshComponent2->SetCanEverAffectNavigation(false);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_GameTraceChannel4, ECR_Ignore);
	GlassMeshComponent2->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	GlassMeshComponent3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassMeshComponent3"));
	GlassMeshComponent3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	GlassMeshComponent3->SetCanEverAffectNavigation(false);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_GameTraceChannel4, ECR_Ignore);
	GlassMeshComponent3->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	HelperComponent->OnTransformSave.AddUObject(this, &AWindow::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AWindow::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AWindow::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AWindow::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AWindow::OnReadState);
	FlatComponent->Type = EFlatType::FT_Movable;
	bCrashed1 = false;
	bCrashed2 = false;
	bCrashed3 = false;
	bBoarded = false;
}

void AWindow::BeginDestroy()
{
	AActor::BeginDestroy();
	for (int32 i = 0; i < m_NavLinks.Num(); i++)
	{
		if (m_NavLinks[i]->IsValidLowLevel() && !m_NavLinks[i]->IsPendingKill())
		{
			m_NavLinks[i]->Destroy();
		}
	}
	m_NavLinks.SetNum(0);
}

void AWindow::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_pSosed = ASosed::FindSosed();
	m_bNoLinks = true;
	m_bPointsBuilt = false;
	m_bSavedBoarded[0] = bBoarded;
	m_bSavedCrashed1[0] = bCrashed1;
	m_bSavedCrashed2[0] = bCrashed2;
	m_bSavedCrashed3[0] = bCrashed3;
}

void AWindow::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	// the objects that broke a glass part are forgotten after 0.7 seconds
	TArray<TDoubleLinkedList<FWindowHit>::TDoubleLinkedListNode*> Removed;
	for (TDoubleLinkedList<FWindowHit>::TDoubleLinkedListNode* pNode = m_HitActors.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		pNode->GetValue().fTime += DeltaSeconds;
		if (pNode->GetValue().fTime > 0.7f)
		{
			Removed.Add(pNode);
		}
	}
	for (int32 i = 0; i < Removed.Num(); i++)
	{
		m_HitActors.RemoveNode(Removed[i]);
	}
	if (!m_pSosed)
	{
		return;
	}
	if (!m_bPointsBuilt)
	{
		// the Neighbor's points: 60 out of the room in front of each glass part, on the floor under it (the first
		// one must have the floor 50 to 100 under the window, else there are none)
		m_bPointsBuilt = true;
		ARoom* pRoom = ARoom::FindRoom(this);
		if (pRoom)
		{
			for (int32 i = 0; i < pRoom->m_Windows.Num(); i++)
			{
				if (pRoom->m_Windows[i].pWindow == this)
				{
					FVector vDirection = pRoom->m_Windows[i].Direction;
					for (int32 j = 0; j < GetGlassesCount(); j++)
					{
						FBox Box = GetGlass(j)->Bounds.GetBox();
						FVector vStart = Box.GetCenter() - vDirection * 60.0f;
						FCollisionQueryParams Params;
						Params.AddIgnoredActor(this);
						Params.AddIgnoredActor(m_pSosed);
						FHitResult Hit;
						FVector vPoint;
						if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart - FVector(0.0f, 0.0f, 200.0f), ECC_PhysicsBody, Params))
						{
							if (j == 0 && (FMath::Abs(GetPrimitiveComponent()->Bounds.GetBox().Min.Z - Hit.ImpactPoint.Z) < 50.0f || FMath::Abs(GetPrimitiveComponent()->Bounds.GetBox().Min.Z - Hit.ImpactPoint.Z) > 100.0f))
							{
								break;
							}
							vPoint = FVector(Hit.ImpactPoint.X, Hit.ImpactPoint.Y, Hit.ImpactPoint.Z + m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
						}
						else
						{
							vPoint = FVector(vStart.X, vStart.Y, GetPrimitiveComponent()->Bounds.GetBox().Min.Z);
							if (j == 0)
							{
								break;
							}
						}
						FlatComponent->BuildSosedPoint(vPoint, vDirection.ToOrientationRotator().Yaw);
					}
					break;
				}
			}
		}
	}
	if (m_pSosed->m_eState == ENeighborState::NS_ATTACK && !bBoarded)
	{
		if (m_bNoLinks)
		{
			// a link through each glass part higher than 60, 65 to both sides at the floor (a long one when a side
			// has no floor within 300)
			m_bNoLinks = false;
			for (int32 i = 0; i < m_NavLinks.Num(); i++)
			{
				m_NavLinks[i]->Destroy();
			}
			m_NavLinks.SetNum(0);
			for (int32 i = 0; i < 3; i++)
			{
				UStaticMeshComponent* pGlass = NULL;
				if (i == 0)
				{
					if (GlassMeshComponent1->StaticMesh)
					{
						pGlass = GlassMeshComponent1;
					}
				}
				else if (i == 1)
				{
					if (GlassMeshComponent2->StaticMesh)
					{
						pGlass = GlassMeshComponent2;
					}
				}
				else if (i == 2)
				{
					if (GlassMeshComponent3->StaticMesh)
					{
						pGlass = GlassMeshComponent3;
					}
				}
				if (pGlass)
				{
					FBox Box = pGlass->Bounds.GetBox();
					if (Box.GetExtent().Z * 2.0f > 60.0f)
					{
						FHitResult HitLeft;
						FRotator rLeft = GetActorRotation();
						rLeft.Yaw += 90.0f;
						FVector vLeft = pGlass->Bounds.GetBox().GetCenter() + rLeft.Vector() * 65.0f;
						FHitResult HitRight;
						FRotator rRight = GetActorRotation();
						rRight.Yaw -= 90.0f;
						FVector vRight = pGlass->Bounds.GetBox().GetCenter() + rRight.Vector() * 65.0f;
						FCollisionQueryParams Params;
						Params.AddIgnoredActor(this);
						Params.AddIgnoredActor(m_pSosed);
						bool bLeftHit = GetWorld()->LineTraceSingleByChannel(HitLeft, vLeft, vLeft - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody, Params);
						if (!bLeftHit)
						{
							GetWorld()->LineTraceSingleByChannel(HitLeft, vLeft, vLeft - FVector(0.0f, 0.0f, 999999.0f), ECC_PhysicsBody, Params);
						}
						bool bLeftLong = !bLeftHit;
						bool bRightHit = GetWorld()->LineTraceSingleByChannel(HitRight, vRight, vRight - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody, Params);
						if (!bRightHit)
						{
							GetWorld()->LineTraceSingleByChannel(HitRight, vRight, vRight - FVector(0.0f, 0.0f, 999999.0f), ECC_PhysicsBody, Params);
						}
						bool bRightLong = !bRightHit;
						ANavLinkProxy* pLink = GetWorld()->SpawnActor<ANavLinkProxy>();
						pLink->SetActorLocation(pGlass->Bounds.GetBox().GetCenter());
						pLink->PointLinks[0].AreaClass = UNavArea_WindowLong::StaticClass();
						pLink->PointLinks[0].Left = pLink->GetRootComponent()->ComponentToWorld.Inverse().TransformPosition(HitLeft.ImpactPoint);
						pLink->PointLinks[0].Right = pLink->GetRootComponent()->ComponentToWorld.Inverse().TransformPosition(HitRight.ImpactPoint);
						pLink->GetRootComponent()->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
						// a long link only down
						if (!bLeftLong && !bRightLong)
						{
							pLink->PointLinks[0].Direction = ENavLinkDirection::BothWays;
						}
						else if (pLink->PointLinks[0].Left.Z <= pLink->PointLinks[0].Right.Z)
						{
							pLink->PointLinks[0].Direction = ENavLinkDirection::RightToLeft;
						}
						else
						{
							pLink->PointLinks[0].Direction = ENavLinkDirection::LeftToRight;
						}
						m_NavLinks.Add(pLink);
					}
				}
			}
		}
	}
	else if (!m_bNoLinks || m_NavLinks.Num() > 0)
	{
		m_bNoLinks = true;
		for (int32 i = 0; i < m_NavLinks.Num(); i++)
		{
			m_NavLinks[i]->Destroy();
		}
		m_NavLinks.SetNum(0);
	}
}

// Breaks a glass part or makes it whole. Broken, it is hidden and lets everything through; broken once the window is
// initialized, a destructible of its GlassDestructibleMesh is spawned in its place and damaged fully so that it
// shatters, and the window's sound plays (heard by the Neighbor unless he broke it). The glass parts are 0 to 2
// (GlassMeshComponent1 to 3); whole again, a part blocks and is shown as before. Another index does nothing; the
// part must exist
void AWindow::SetCrashed(int32 Index, bool bCrashed, bool bBySosed)
{
	UStaticMeshComponent* pGlass;
	UDestructibleMesh* pMesh;
	if (Index == 0)
	{
		pGlass = GlassMeshComponent1;
		pMesh = GlassDestructibleMesh1;
		bCrashed1 = bCrashed;
	}
	else if (Index == 1)
	{
		pGlass = GlassMeshComponent2;
		pMesh = GlassDestructibleMesh2;
		bCrashed2 = bCrashed;
	}
	else if (Index == 2)
	{
		pGlass = GlassMeshComponent3;
		pMesh = GlassDestructibleMesh3;
		bCrashed3 = bCrashed;
	}
	else
	{
		return;
	}
	if (!pGlass)
	{
		return;
	}
	if (!bCrashed)
	{
		pGlass->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		pGlass->SetVisibility(true);
		return;
	}
	pGlass->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	pGlass->SetVisibility(false);
	if (IsActorInitialized())
	{
		// shattered: its destructible in its place, fully damaged
		ADestructibleActor* pDestructible = GetWorld()->SpawnActor<ADestructibleActor>(pGlass->GetComponentLocation(), pGlass->GetComponentRotation());
		pDestructible->GetDestructibleComponent()->SetDestructibleMesh(pMesh);
		pDestructible->GetDestructibleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		pDestructible->GetDestructibleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
		pDestructible->GetDestructibleComponent()->ApplyRadiusDamage(10000.0f, pDestructible->GetDestructibleComponent()->Bounds.GetSphere().Center, 1000.0f, 1000.0f, true);
		PlaySound(Sound, true, !bBySosed, pGlass->Bounds.GetBox().GetCenter());
	}
}

// Whether a glass part is broken: index 0 to 2 (bCrashed1 to bCrashed3), one of the parts in use (the first
// GetGlassesCount() ones, which have a mesh); another one is a mistake of the caller (it is checked) and gives the
// last part
bool AWindow::GetCrashed(int32 index)
{
	check(index < GetGlassesCount());
	if (index == 0)
	{
		return bCrashed1;
	}
	if (index == 1)
	{
		return bCrashed2;
	}
	return bCrashed3;
}

UStaticMeshComponent* AWindow::GetGlass(int32 Index)
{
	if (Index == 0)
	{
		return GlassMeshComponent1;
	}
	if (Index == 1)
	{
		return GlassMeshComponent2;
	}
	return GlassMeshComponent3;
}

int32 AWindow::GetGlassesCount()
{
	for (int32 i = 0; i < 3; i++)
	{
		if (!GetGlass(i)->StaticMesh)
		{
			return i;
		}
	}
	return 3;
}

void AWindow::OnTransformSave(int32 Index)
{
	m_bSavedBoarded[Index] = bBoarded;
	m_bSavedCrashed1[Index] = bCrashed1;
	m_bSavedCrashed2[Index] = bCrashed2;
	m_bSavedCrashed3[Index] = bCrashed3;
}

void AWindow::OnTransformSet(int32 Index, bool bInstant)
{
	SetBoarded(m_bSavedBoarded[Index]);
	SetCrashed(0, m_bSavedCrashed1[Index], false);
	SetCrashed(1, m_bSavedCrashed2[Index], false);
	SetCrashed(2, m_bSavedCrashed3[Index], false);
}

void AWindow::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedBoarded[Index] == bBoarded && m_bSavedCrashed1[Index] == bCrashed1 && m_bSavedCrashed2[Index] == bCrashed2 && m_bSavedCrashed3[Index] == bCrashed3;
	}
}

void AWindow::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedBoarded[i];
		Ar << m_bSavedCrashed1[i];
		Ar << m_bSavedCrashed2[i];
		Ar << m_bSavedCrashed3[i];
	}
}

void AWindow::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedBoarded[i];
		Ar << m_bSavedCrashed1[i];
		Ar << m_bSavedCrashed2[i];
		Ar << m_bSavedCrashed3[i];
	}
}
void AWindow::RefreshGameData()
{
	AFlatActor::RefreshGameData();
	// the glass parts not broken at the start are whole again
	if (!m_bSavedCrashed1[0])
	{
		bCrashed1 = false;
		if (GlassMeshComponent1)
		{
			GlassMeshComponent1->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent1->SetVisibility(true);
		}
	}
	if (!m_bSavedCrashed2[0])
	{
		bCrashed2 = false;
		if (GlassMeshComponent2)
		{
			GlassMeshComponent2->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent2->SetVisibility(true);
		}
	}
	if (!m_bSavedCrashed3[0])
	{
		bCrashed3 = false;
		if (GlassMeshComponent3)
		{
			GlassMeshComponent3->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent3->SetVisibility(true);
		}
	}
}

void AWindow::OnCrash(AActor* pActor, const FVector& NormalImpulse, UPrimitiveComponent* pComponent)
{
	bool bJustHit = false;
	for (TDoubleLinkedList<FWindowHit>::TDoubleLinkedListNode* pNode = m_HitActors.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pActor == pActor)
		{
			bJustHit = true;
			break;
		}
	}
	if (!pActor || !pActor->GetClass()->IsChildOf<AFlatActor>())
	{
		return;
	}
	float fImpulse = NormalImpulse.Size();
	if (fImpulse <= 0.0f || bJustHit)
	{
		return;
	}
	for (int32 i = 0; i < 3; i++)
	{
		bool bCrashed;
		UStaticMeshComponent* pGlass;
		if (i == 0)
		{
			bCrashed = bCrashed1;
			pGlass = GlassMeshComponent1;
		}
		else if (i == 1)
		{
			bCrashed = bCrashed2;
			pGlass = GlassMeshComponent2;
		}
		else
		{
			bCrashed = bCrashed3;
			pGlass = GlassMeshComponent3;
		}
		if (!bCrashed && pGlass == pComponent)
		{
			SetCrashed(i, true, false);
			FWindowHit Hit;
			Hit.pActor = pActor;
			Hit.fTime = 0.0f;
			m_HitActors.AddTail(Hit);
			m_nHeardCount++;
			return;
		}
	}
}

void AWindow::SetBoarded(bool bNewBoarded)
{
	bBoarded = bNewBoarded;
	if (bNewBoarded)
	{
		BoardMeshComponent1->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		BoardMeshComponent1->SetVisibility(true);
		BoardMeshComponent2->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		BoardMeshComponent2->SetVisibility(true);
		BoardMeshComponent3->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		BoardMeshComponent3->SetVisibility(true);
	}
	else
	{
		BoardMeshComponent1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BoardMeshComponent1->SetVisibility(false);
		BoardMeshComponent2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BoardMeshComponent2->SetVisibility(false);
		BoardMeshComponent3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BoardMeshComponent3->SetVisibility(false);
	}
}
