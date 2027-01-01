#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/SchoolBoard.h"
#include "Components/BoxComponent.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Dummy.h"
#include "Gameplay/PuzzleSchool/BoardMagnet.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/PuzzleSchool/Rifle.h"

ASchoolBoard::ASchoolBoard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	BoardZone = CreateDefaultSubobject<UBoxComponent>(TEXT("BoardZone"));
	BoardZone->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	BoardZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoardZone->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	BoardZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	DropZone = CreateDefaultSubobject<UBoxComponent>(TEXT("DropZone"));
	DropZone->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	DropZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DropZone->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	DropZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	TeacherZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TeacherZone"));
	TeacherZone->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	TeacherZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TeacherZone->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	TeacherZone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot1 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot1"));
	Slot1->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Slot2 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot2"));
	Slot2->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Slot3 = CreateDefaultSubobject<UBoxComponent>(TEXT("Slot3"));
	Slot3->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	Slot3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->OnFlatHit.AddUObject(this, &ASchoolBoard::OnHit);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ASchoolBoard::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_fTime = 0.0f;
	m_fDropTime = 0.0f;
	m_pHuman = AHuman::FindHuman();
	m_fTeacherTime = UFlatStatics::Random(0.0f, 1.0f);
	m_bTeacher = false;
}

bool ASchoolBoard::CheckSlots()
{
	bool bSolved = true;
	for (int32 i = 0; i < 3; i++)
	{
		FString Key;
		FBox Box;
		if (i == 0)
		{
			Box = Slot1->Bounds.GetBox();
			Key = Slot1Key;
		}
		else if (i == 1)
		{
			Box = Slot2->Bounds.GetBox();
			Key = Slot2Key;
		}
		else
		{
			Box = Slot3->Bounds.GetBox();
			Key = Slot3Key;
		}
		FCollisionShape Shape = FCollisionShape::MakeBox(Box.GetExtent());
		TArray<FOverlapResult> Overlaps;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		bool bFound = false;
		if (GetWorld()->OverlapMultiByChannel(Overlaps, Box.GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params))
		{
			for (int32 j = 0; j < Overlaps.Num(); j++)
			{
				if (Overlaps[j].GetActor())
				{
					ABoardMagnet* pMagnet = Cast<ABoardMagnet>(Overlaps[j].GetActor());
					if (pMagnet && pMagnet->Key == Key)
					{
						bFound = true;
						break;
					}
				}
			}
		}
		if (!bFound)
		{
			bSolved = false;
			break;
		}
	}
	// the reward is given once (it is the rifle)
	for (TGameObjectIterator<ARifle> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			bSolved = false;
		}
	}
	return bSolved;
}

void ASchoolBoard::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	m_fDropTime -= DeltaSeconds;
	if (m_fDropTime <= 0.0f && m_pHuman)
	{
		if (!CheckSlots())
		{
			if (BoardZone->IsOverlappingActor(m_pHuman))
			{
				// the player faces the board from the drop zone's side
				FVector vBoard = (BoardZone->Bounds.GetBox().GetCenter() - DropZone->Bounds.GetBox().GetCenter()).GetSafeNormal();
				if ((vBoard | m_pHuman->GetActorRotation().Vector()) > 0.75f && !m_bTeacher)
				{
					if (m_Papers.Num() > 15)
					{
						for (int32 i = 0; i < m_Papers.Num(); i++)
						{
							if (m_Papers[i]->FlatComponent->Mode == EFlatMode::FM_Free || !m_Papers[i]->IsValidLowLevel() || m_Papers[i]->IsPendingKill())
							{
								if (m_Papers[i]->IsValidLowLevel() && !m_Papers[i]->IsPendingKill())
								{
									m_Papers[i]->Destroy();
								}
								m_Papers.RemoveAt(i);
								i--;
								if (m_Papers.Num() < 16)
								{
									break;
								}
							}
						}
					}
					m_fDropTime = UFlatStatics::Random(0.25f, 0.75f);
					// a paper from the drop zone, thrown at the board (above it)
					FBox DropBox = DropZone->Bounds.GetBox();
					FVector vHidden(0.0f, 0.0f, -3000.0f);
					int32 nDrop = UFlatStatics::RandomInt(Drops.Num());
					AFlatActor* pPaper = Cast<AFlatActor>(GetWorld()->SpawnActor(Drops[nDrop].Class, &vHidden, &FRotator::ZeroRotator));
					pPaper->SetActorLocation(FVector(UFlatStatics::Random(DropBox.Min.X, DropBox.Max.X), UFlatStatics::Random(DropBox.Min.Y, DropBox.Max.Y), UFlatStatics::Random(DropBox.Min.Z, DropBox.Max.Z)));
					pPaper->GetFlatComponent()->m_bDestroyOnRestore = true;
					FBox BoardBox = BoardZone->Bounds.GetBox().ExpandBy(-50.0f);
					float fX = UFlatStatics::Random(BoardBox.Min.X, BoardBox.Max.X);
					float fY = UFlatStatics::Random(BoardBox.Min.Y, BoardBox.Max.Y);
					float fZ = UFlatStatics::Random(BoardBox.Min.Z, BoardBox.Max.Z) + 300.0f;
					FVector vTarget(fX, fY, fZ);
					pPaper->GetPrimitiveComponent()->SetPhysicsLinearVelocity((vTarget - pPaper->GetActorLocation()).GetSafeNormal() * Drops[nDrop].Speed);
					pPaper->SetActorRotation(FRotator(0.0f, (vTarget - pPaper->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw, 0.0f));
					if (pPaper->GetClass() != RewardClass)
					{
						AChildPapep* pChild = Cast<AChildPapep>(pPaper);
						m_Papers.Add(pChild);
					}
				}
			}
		}
		else
		{
			// solved: the reward in front of the player
			FVector vEyes;
			FRotator rView;
			m_pHuman->GetActorEyesViewPoint(vEyes, rView);
			rView.Pitch = 0.0f;
			rView.Roll = 0.0f;
			FVector vLocation = vEyes + rView.Vector() * 20.0f;
			vLocation.Z += 40.0f;
			GetWorld()->SpawnActor(RewardClass, &vLocation, &FRotator::ZeroRotator);
		}
	}
	// the teacher, every second
	m_fTeacherTime -= DeltaSeconds;
	if (m_fTeacherTime <= 0.0f)
	{
		m_fTeacherTime = fmodf(m_fTeacherTime, 1.0f);
		m_bTeacher = false;
		TArray<FOverlapResult> Overlaps;
		if (GetWorld()->OverlapMultiByChannel(Overlaps, TeacherZone->Bounds.GetBox().GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, FCollisionShape::MakeBox(TeacherZone->Bounds.GetBox().GetExtent())))
		{
			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				if (Overlaps[i].GetActor() && Overlaps[i].GetActor()->IsA(ADummy::StaticClass()))
				{
					m_bTeacher = true;
					break;
				}
			}
		}
	}
}

void ASchoolBoard::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	UPrimitiveComponent* pPrimitive = GetPrimitiveComponent();
	if (NormalImpulse.Size() / pPrimitive->GetBodyInstance()->GetBodyMass() >= 100.0f)
	{
		// knocks the magnets off the board
		FCollisionShape Shape = FCollisionShape::MakeBox(GetPrimitiveComponent()->Bounds.GetBox().GetExtent());
		TArray<FOverlapResult> Overlaps;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		if (GetWorld()->OverlapMultiByChannel(Overlaps, GetPrimitiveComponent()->Bounds.GetBox().GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params))
		{
			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				if (Overlaps[i].GetActor())
				{
					ABoardMagnet* pMagnet = Cast<ABoardMagnet>(Overlaps[i].GetActor());
					if (pMagnet && pMagnet->GetFlatComponent()->Mode == EFlatMode::FM_Fixed)
					{
						pMagnet->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
					}
				}
			}
		}
	}
}
