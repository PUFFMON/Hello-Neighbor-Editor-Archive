// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Room.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Window.h"

ARoom::ARoom()
{
	m_nCountRegions = 5;
	PrimaryActorTick.bCanEverTick = true;
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpriteComponent"));
	RootComponent = SpriteComponent;
	Region = CreateDefaultSubobject<UBoxComponent>(TEXT("Region"));
	Region->AttachToComponent(SpriteComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Region2 = CreateDefaultSubobject<UBoxComponent>(TEXT("Region2"));
	Region2->AttachToComponent(SpriteComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Region2->SetBoxExtent(FVector::ZeroVector);
	Region3 = CreateDefaultSubobject<UBoxComponent>(TEXT("Region3"));
	Region3->AttachToComponent(SpriteComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Region3->SetBoxExtent(FVector::ZeroVector);
	Region4 = CreateDefaultSubobject<UBoxComponent>(TEXT("Region4"));
	Region4->AttachToComponent(SpriteComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Region4->SetBoxExtent(FVector::ZeroVector);
	Region5 = CreateDefaultSubobject<UBoxComponent>(TEXT("Region5"));
	Region5->AttachToComponent(SpriteComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Region5->SetBoxExtent(FVector::ZeroVector);
	for (int32 i = 0; i < 5; ++i)
	{
		UBoxComponent* pRegion = GetRegion(i);
		pRegion->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		pRegion->SetCanEverAffectNavigation(false);
	}
}

void ARoom::BeginPlay()
{
	Super::BeginPlay();
	for (int32 i = 0; i < 5; ++i)
	{
		if (GetRegion(i)->Bounds.GetBox().GetSize().SizeSquared() <= 25.0f)
		{
			m_nCountRegions = i;
			break;
		}
	}
	for (int32 j = 0; j < m_nCountRegions; ++j)
	{
		FBox box = GetRegion(j)->Bounds.GetBox();
		box.Min -= FVector(150.0f, 150.0f, 0.0f);
		box.Max += FVector(150.0f, 150.0f, 0.0f);
		TArray<FOverlapResult> overlaps;
		GetWorld()->OverlapMultiByChannel(overlaps, box.GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, FCollisionShape::MakeBox(box.GetExtent()));
		for (int32 i = 0; i < overlaps.Num(); ++i)
		{
			AActor* pActor = overlaps[i].GetActor();
			if (!pActor)
			{
				continue;
			}
			if (ADoor* pDoor = Cast<ADoor>(pActor))
			{
				doors.AddUnique(pDoor);
			}
			if (AWindow* pWindow = Cast<AWindow>(pActor))
			{
				FRotator rotation = pWindow->GetActorRotation();
				rotation.Yaw += 90.0f;
				FVector toOut = rotation.Vector();
				const FVector toInner = (box.GetCenter() - pWindow->GetCenter()).GetSafeNormal();
				if (FVector::DotProduct(toOut, toInner) > 0.0f)
				{
					toOut = -toOut;
				}
				if (!FindWindow(pWindow))
				{
					windows.Add(FWindow(pWindow, toOut));
				}
			}
		}
	}
}

UBoxComponent* ARoom::GetRegion(int32 index)
{
	switch (index)
	{
	case 0:
		return Region;
	case 1:
		return Region2;
	case 2:
		return Region3;
	case 3:
		return Region4;
	default:
		return Region5;
	}
}

int32 ARoom::GetFloor()
{
	return 0;
}

TArray<ADoor*>& ARoom::GetDoors()
{
	return doors;
}

TArray<ARoom::FWindow>& ARoom::GetWindows()
{
	return windows;
}

ARoom::FWindow* ARoom::FindWindow(AWindow* pWindow)
{
	for (int32 i = 0; i < windows.Num(); ++i)
	{
		if (windows[i].pWindow == pWindow)
		{
			return &windows[i];
		}
	}
	return nullptr;
}

bool ARoom::IsMyDoor(ADoor* pDoor) const
{
	for (ADoor* pMyDoor : doors)
	{
		if (pMyDoor == pDoor)
		{
			return true;
		}
	}
	return false;
}

void ARoom::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
