#include "HelloNeighborReborn.h"
#include "Gameplay/Room.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Window.h"

TArray<ARoom*> ARoom::m_Rooms;

ARoom::ARoom()
	: m_nRegions(5)
{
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
	for (int32 i = 0; i < 5; i++)
	{
		GetRegion(i)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetRegion(i)->SetCanEverAffectNavigation(false);
	}
}

void ARoom::BeginPlay()
{
	Super::BeginPlay();
	m_Rooms.AddUnique(this);
	for (int32 i = 0; i < 5; i++)
	{
		if (GetRegion(i)->Bounds.GetBox().GetSize().Size() <= 5.0f)
		{
			m_nRegions = i;
			break;
		}
	}
	for (int32 i = 0; i < GetRegionsCount(); i++)
	{
		FBox Box = GetRegion(i)->Bounds.GetBox().ExpandBy(FVector(150.0f, 150.0f, 0.0f));
		TArray<FOverlapResult> Overlaps;
		GetWorld()->OverlapMultiByChannel(Overlaps, Box.GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, FCollisionShape::MakeBox(Box.GetExtent()));
		for (int32 j = 0; j < Overlaps.Num(); j++)
		{
			if (Overlaps[j].GetActor())
			{
				ADoor* pDoor = Cast<ADoor>(Overlaps[j].GetActor());
				if (pDoor)
				{
					m_Doors.AddUnique(pDoor);
				}
				AWindow* pWindow = Cast<AWindow>(Overlaps[j].GetActor());
				if (pWindow)
				{
					FRotator Rotation = pWindow->GetActorRotation();
					FVector Direction = FRotator(Rotation.Pitch, Rotation.Yaw + 90.0f, Rotation.Roll).Vector();
					if ((Direction | (Box.GetCenter() - pWindow->GetCenter()).GetSafeNormal()) > 0.0f)
					{
						Direction = -Direction;
					}
					m_Windows.AddUnique(FRoomWindow(Direction, pWindow));
				}
			}
		}
	}
}

void ARoom::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	m_Rooms.Remove(this);
	Super::EndPlay(EndPlayReason);
}

void ARoom::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

ARoom* ARoom::FindRoom(const FVector& Location)
{
	for (ARoom* pRoom : m_Rooms)
	{
		if (!IsValid(pRoom))
		{
			continue;
		}
		for (int32 i = 0; i < pRoom->GetRegionsCount(); i++)
		{
			if (pRoom->GetRegion(i)->Bounds.GetBox().IsInside(Location))
			{
				return pRoom;
			}
		}
	}
	return nullptr;
}

ARoom* ARoom::FindRoom(AWindow* pWindow)
{
	for (ARoom* pRoom : m_Rooms)
	{
		if (!IsValid(pRoom))
		{
			continue;
		}
		TArray<FRoomWindow>& Windows = pRoom->GetWindows();
		for (int32 i = 0; i < Windows.Num(); i++)
		{
			if (Windows[i].pWindow == pWindow)
			{
				return pRoom;
			}
		}
	}
	return nullptr;
}

TArray<ADoor*>& ARoom::GetDoors()
{
	return m_Doors;
}

TArray<FRoomWindow>& ARoom::GetWindows()
{
	return m_Windows;
}

int32 ARoom::GetFloor()
{
	return 0;
}

UBoxComponent* ARoom::GetRegion(int32 Index)
{
	if (Index == 0)
	{
		return Region;
	}
	if (Index == 1)
	{
		return Region2;
	}
	if (Index == 2)
	{
		return Region3;
	}
	if (Index == 3)
	{
		return Region4;
	}
	return Region5;
}

int32 ARoom::GetRegionsCount()
{
	return m_nRegions;
}

bool ARoom::HasDoor(ADoor* pDoor)
{
	return m_Doors.Contains(pDoor);
}