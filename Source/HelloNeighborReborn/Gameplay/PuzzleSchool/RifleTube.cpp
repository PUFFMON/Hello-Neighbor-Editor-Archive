#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleTube.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"

ARifleTube::ARifleTube()
{
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	RootComponent = SkeletalMeshComponent;
	DangerZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DangerZoneBox"));
	DangerZoneBox->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	DangerZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	OutZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OutZoneBox"));
	OutZoneBox->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	OutZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	InZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("InZoneBox"));
	InZoneBox->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	InZoneBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void ARifleTube::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_fCheckTime = UFlatStatics::Random(0.0f, 0.5f);
}

void ARifleTube::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	for (int32 i = 0; i < m_Objects.Num(); i++)
	{
		if (m_Objects[i].nState == 0)
		{
			// into the in zone at 1000
			float fStep = DeltaSeconds * 1000.0f;
			FVector vPoint = InZoneBox->Bounds.GetBox().GetCenter();
			FBox Box = m_Objects[i].pActor->GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-m_Objects[i].pActor->GetActorLocation());
			if ((vPoint - m_Objects[i].pActor->GetActorLocation() - Box.GetCenter()).Size() > fStep)
			{
				m_Objects[i].pActor->SetActorLocation(m_Objects[i].pActor->GetActorLocation() + (vPoint - m_Objects[i].pActor->GetActorLocation() - Box.GetCenter()).GetSafeNormal() * fStep);
			}
			else
			{
				m_Objects[i].vScale = m_Objects[i].pActor->GetActorScale3D();
				m_Objects[i].nState = 1;
				m_Objects[i].pActor->SetActorLocation(vPoint - Box.GetCenter());
			}
		}
		else if (m_Objects[i].nState == 1)
		{
			// shrinks at 10
			float fStep = DeltaSeconds * 10.0f;
			if (m_Objects[i].pActor->GetActorScale3D().Size() > fStep)
			{
				m_Objects[i].pActor->SetActorScale3D(m_Objects[i].pActor->GetActorScale3D() - m_Objects[i].pActor->GetActorScale3D().GetSafeNormal() * fStep);
			}
			else
			{
				m_Objects[i].nState = 2;
				m_Objects[i].fTime = 0.75f;
				SkeletalMeshComponent->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				SkeletalMeshComponent->PlayAnimation(AnimationReturn, false);
			}
		}
		else if (m_Objects[i].nState == 2)
		{
			m_Objects[i].fTime -= DeltaSeconds;
			if (m_Objects[i].fTime <= 0.0f)
			{
				m_Objects[i].nState = 3;
				FVector vPoint = OutZoneBox->Bounds.GetBox().GetCenter();
				FBox Box = m_Objects[i].pActor->GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-m_Objects[i].pActor->GetActorLocation());
				m_Objects[i].pActor->SetActorLocation(vPoint - Box.GetCenter());
			}
		}
		else if (m_Objects[i].nState == 3)
		{
			// grows back to its scale at 10 and is free again
			float fStep = DeltaSeconds * 10.0f;
			if ((m_Objects[i].vScale - m_Objects[i].pActor->GetActorScale3D()).Size() > fStep)
			{
				m_Objects[i].pActor->SetActorScale3D(m_Objects[i].pActor->GetActorScale3D() + (m_Objects[i].vScale - m_Objects[i].pActor->GetActorScale3D()).GetSafeNormal() * fStep);
			}
			else
			{
				m_Objects[i].pActor->SetActorScale3D(m_Objects[i].vScale);
				m_Objects[i].pActor->FlatComponent->SetMode(EFlatMode::FM_Free);
				m_Objects.RemoveAt(i);
				i--;
			}
		}
	}
	for (int32 i = 0; i < m_Awards.Num(); i++)
	{
		if (m_Awards[i].nState == 0)
		{
			m_Awards[i].fTime -= DeltaSeconds;
			if (m_Awards[i].fTime <= 0.0f)
			{
				m_Awards[i].nState = 1;
			}
		}
		else if (m_Awards[i].nState == 1)
		{
			// grows to 1 at 10 and is free
			float fStep = DeltaSeconds * 10.0f;
			if ((FVector(1.0f, 1.0f, 1.0f) - m_Awards[i].pActor->GetActorScale3D()).Size() > fStep)
			{
				m_Awards[i].pActor->SetActorScale3D(m_Awards[i].pActor->GetActorScale3D() + (FVector(1.0f, 1.0f, 1.0f) - m_Awards[i].pActor->GetActorScale3D()).GetSafeNormal() * fStep);
			}
			else
			{
				m_Awards[i].pActor->SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
				m_Awards[i].pActor->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
				m_Awards.RemoveAt(i);
				i--;
			}
		}
	}
	// every half second takes the free physic objects of the danger zone
	m_fCheckTime -= DeltaSeconds;
	if (m_fCheckTime <= 0.0f)
	{
		m_fCheckTime += 0.5f;
		TArray<FOverlapResult> Overlaps;
		FBox Box = DangerZoneBox->Bounds.GetBox();
		if (GetWorld()->OverlapMultiByChannel(Overlaps, Box.GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, FCollisionShape::MakeBox(Box.GetExtent())))
		{
			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				if (Overlaps[i].GetActor())
				{
					AFlatActor* pActor = Cast<AFlatActor>(Overlaps[i].GetActor());
					if (pActor && pActor->GetFlatComponent()->Type == EFlatType::FT_Physic && pActor->GetFlatComponent()->Mode == EFlatMode::FM_Free && !pActor->GetClass()->IsChildOf<ABullet>())
					{
						m_Objects.Add(FTubeObject());
						m_Objects[m_Objects.Num() - 1].nState = 0;
						m_Objects[m_Objects.Num() - 1].pActor = pActor;
						m_Objects[m_Objects.Num() - 1].pActor->GetFlatComponent()->SetMode(EFlatMode::FM_Fixed);
					}
				}
			}
		}
	}
}

void ARifleTube::GiveAward(UClass* AwardClass)
{
	AFlatActor* pAward = Cast<AFlatActor>(GetWorld()->SpawnActor(AwardClass));
	pAward->SetActorScale3D(FVector(0.0f, 0.0f, 0.0f));
	FVector vPoint = OutZoneBox->Bounds.GetBox().GetCenter();
	FBox Box = pAward->GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-pAward->GetActorLocation());
	pAward->SetActorLocation(vPoint - Box.GetCenter());
	pAward->GetFlatComponent()->SetMode(EFlatMode::FM_Fixed);
	m_Awards.Add(FTubeAward());
	m_Awards[m_Awards.Num() - 1].pActor = pAward;
	m_Awards[m_Awards.Num() - 1].nState = 0;
	m_Awards[m_Awards.Num() - 1].fTime = 0.875f;
	SkeletalMeshComponent->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	SkeletalMeshComponent->PlayAnimation(AnimationAward, false);
}
