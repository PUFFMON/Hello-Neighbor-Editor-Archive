// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Window.h"
#include "Framework/Util.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Components/DestructibleComponent.h"
#include "PhysicsEngine/DestructibleActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Room.h"
#include "Gameplay/Sosed/NavArea_WindowLong.h"
#include "Gameplay/Sosed/Sosed.h"

AWindow::FCollision::FCollision(AActor* _pActor, float _timer)
{
	pActor = _pActor;
	timer = _timer;
}

AWindow::FCollision::FCollision()
{
	pActor = nullptr;
	timer = 0.0f;
}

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
	FlatComponent->Type = EFlatType::FT_Movable;
	bCrashed1 = false;
	bCrashed2 = false;
	bCrashed3 = false;
	bBoarded = false;
	m_CrashedWindow.SetNum(3);
}

void AWindow::BeginDestroy()
{
	Super::BeginDestroy();
	for (int32 i = 0; i < pathProxys.Num(); i++)
	{
		if (pathProxys[i]->IsValidLowLevel() && !pathProxys[i]->IsPendingKill())
		{
			pathProxys[i]->Destroy();
		}
	}
	pathProxys.SetNum(0);
}

void AWindow::BeginPlay()
{
	Super::BeginPlay();
	pSosed = ASosed::FindSosed();
	longMode = true;
	initedPoints = false;
	m_CrashedWindow[0] = bCrashed1;
	m_CrashedWindow[1] = bCrashed2;
	m_CrashedWindow[2] = bCrashed3;
}

void AWindow::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	TArray<TDoubleLinkedList<FCollision>::TDoubleLinkedListNode*> Removed;
	for (TDoubleLinkedList<FCollision>::TDoubleLinkedListNode* pNode = collisions.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		pNode->GetValue().timer += DeltaSeconds;
		if (pNode->GetValue().timer > 0.7f)
		{
			Removed.Add(pNode);
		}
	}
	for (int32 i = 0; i < Removed.Num(); i++)
	{
		collisions.RemoveNode(Removed[i]);
	}
	if (!pSosed)
	{
		return;
	}
	if (!initedPoints)
	{
		initedPoints = true;
		for (TObjectIterator<ARoom> it; it; ++it)
		{
			if (!it->IsActorInitialized())
			{
				continue;
			}
			ARoom::FWindow* pInfo = it->FindWindow(this);
			if (!pInfo)
			{
				continue;
			}
			// the places on the floor behind the window where the neighbor can stand
			const FVector vDirection = pInfo->outDirection;
			for (int32 i = 0; i < GetGlassesCount(); i++)
			{
				const FVector vStart = GetGlass(i)->Bounds.GetBox().GetCenter() - vDirection * 60.0f;
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(this);
				Params.AddIgnoredActor(pSosed);
				FHitResult Hit;
				FVector vPoint;
				if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart - FVector(0.0f, 0.0f, 200.0f), ECC_PhysicsBody, Params))
				{
					if (i == 0)
					{
						const float fHeight = FMath::Abs(GetPrimitiveComponent()->Bounds.GetBox().Min.Z - Hit.ImpactPoint.Z);
						if (fHeight < 50.0f || fHeight > 100.0f)
						{
							break;
						}
					}
					vPoint = FVector(Hit.ImpactPoint.X, Hit.ImpactPoint.Y, Hit.ImpactPoint.Z + pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
				}
				else
				{
					vPoint = FVector(vStart.X, vStart.Y, GetPrimitiveComponent()->Bounds.GetBox().Min.Z);
					if (i == 0)
					{
						break;
					}
				}
				FlatComponent->CalcAddSon(vPoint, vDirection.Rotation().Yaw);
			}
			break;
		}
	}
	if (pSosed->GetState() == ENeighborState::NS_ATTACK && !bBoarded)
	{
		if (longMode)
		{
			longMode = false;
			for (int32 i = 0; i < pathProxys.Num(); i++)
			{
				pathProxys[i]->Destroy();
			}
			pathProxys.SetNum(0);
			for (int32 i = 0; i < 3; i++)
			{
				UStaticMeshComponent* pGlass = nullptr;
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
						Params.AddIgnoredActor(pSosed);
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
						pLink->PointLinks[0].SetAreaClass(UNavArea_WindowLong::StaticClass());
						pLink->PointLinks[0].Left = pLink->GetTransform().Inverse().TransformPosition(HitLeft.ImpactPoint);
						pLink->PointLinks[0].Right = pLink->GetTransform().Inverse().TransformPosition(HitRight.ImpactPoint);
						pLink->GetRootComponent()->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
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
						pathProxys.Add(pLink);
					}
				}
			}
		}
	}
	else if (!longMode || pathProxys.Num() > 0)
	{
		longMode = true;
		for (int32 i = 0; i < pathProxys.Num(); i++)
		{
			pathProxys[i]->Destroy();
		}
		pathProxys.SetNum(0);
	}
}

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
		ADestructibleActor* pDestructible = GetWorld()->SpawnActor<ADestructibleActor>(pGlass->GetComponentLocation(), pGlass->GetComponentRotation());
		pDestructible->GetDestructibleComponent()->SetDestructibleMesh(pMesh);
		pDestructible->GetDestructibleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		pDestructible->GetDestructibleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
		pDestructible->GetDestructibleComponent()->ApplyRadiusDamage(10000.0f, pDestructible->GetDestructibleComponent()->Bounds.GetSphere().Center, 1000.0f, 1000.0f, true);
		PlaySound(Sound, true, !bBySosed, pGlass->Bounds.GetBox().GetCenter());
	}
}

bool AWindow::GetCrashed(int32 index)
{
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

void AWindow::RefreshGameData()
{
	Super::RefreshGameData();
	if (!m_CrashedWindow[0])
	{
		bCrashed1 = false;
		if (GlassMeshComponent1)
		{
			GlassMeshComponent1->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent1->SetVisibility(true);
		}
	}
	if (!m_CrashedWindow[1])
	{
		bCrashed2 = false;
		if (GlassMeshComponent2)
		{
			GlassMeshComponent2->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent2->SetVisibility(true);
		}
	}
	if (!m_CrashedWindow[2])
	{
		bCrashed3 = false;
		if (GlassMeshComponent3)
		{
			GlassMeshComponent3->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			GlassMeshComponent3->SetVisibility(true);
		}
	}
}

void AWindow::OnCollide(AActor* pActor, const FVector& NormalImpulse, UPrimitiveComponent* pComponent)
{
	bool bJustHit = false;
	for (TDoubleLinkedList<FCollision>::TDoubleLinkedListNode* pNode = collisions.GetHead(); pNode; pNode = pNode->GetNextNode())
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
			collisions.AddTail(FCollision(pActor, 0.0f));
			AddChange();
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

FVector AWindow::GetCenterPoint()
{
	return GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
}

void AWindow::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Load(pJsonObject);
	bool bLoadBoarded = false;
	if (pJsonObject->TryGetBoolField(TEXT("Boarded"), bLoadBoarded) && bLoadBoarded && !bBoarded)
	{
		SetBoarded(true);
	}
}

void AWindow::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Save(pJsonObject);
	if (bBoarded)
	{
		pJsonObject->SetBoolField(TEXT("Boarded"), true);
	}
}

#if WITH_EDITOR
void AWindow::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property)
	{
		const FName Name = e.Property->GetFName();
		if (Name == TEXT("bBoarded"))
		{
			SetBoarded(bBoarded);
		}
		else if (Name == TEXT("bCrashed1"))
		{
			SetCrashed(0, bCrashed1, false);
		}
		else if (Name == TEXT("bCrashed2"))
		{
			SetCrashed(1, bCrashed2, false);
		}
		else if (Name == TEXT("bCrashed3"))
		{
			SetCrashed(2, bCrashed3, false);
		}
	}
	Super::PostEditChangeProperty(e);
}

#endif
