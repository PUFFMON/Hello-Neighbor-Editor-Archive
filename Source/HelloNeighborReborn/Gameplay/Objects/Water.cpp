// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"

AWater::AWater()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("StaticMesh'/Engine/EngineMeshes/cube.cube'"));

	PrimaryActorTick.bCanEverTick = true;

	CubeComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxComponent"));
	RootComponent = CubeComponent;
	if (CubeMesh.Succeeded())
	{
		CubeComponent->SetStaticMesh(CubeMesh.Object);
	}
	CubeComponent->bGenerateOverlapEvents = true;
	Mode = EWaterMode::WM_Liquid;

	ElectricComponent->OnSetOn.BindUObject(this, &AWater::OnSetOn);
	ElectricComponent->OnSetOff.BindUObject(this, &AWater::OnSetOff);
}

void AWater::BeginPlay()
{
	Super::BeginPlay();

	PhysicsVolume = nullptr;
	for (TObjectIterator<APhysicsVolume> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetRootComponent()
			&& FVector::Dist(It->GetRootComponent()->Bounds.Origin, GetRootPrimitive()->Bounds.Origin) < 50.0f)
		{
			PhysicsVolume = *It;
			break;
		}
	}
	bItemsFound = 0;
	SetMode(Mode);
}

void AWater::SetMode(EWaterMode NewMode)
{
	Mode = NewMode;
	if (Mode == EWaterMode::WM_Disabled)
	{
		CubeComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CubeComponent->SetVisibility(false);
		for (AFlatActor* Item : Items)
		{
			Item->WaterComponent->LeaveWater(this);
			Item->WaterComponent->LeaveIce(this);
		}
	}
	else
	{
		const bool bIce = Mode == EWaterMode::WM_Ice;
		CubeComponent->SetCollisionProfileName(bIce ? TEXT("BlockAll") : TEXT("OverlapAll"));
		CubeComponent->SetMaterial(0, bIce ? IceMaterial : WaterMaterial);
		CubeComponent->SetVisibility(true);
		for (AFlatActor* Item : Items)
		{
			if (bIce)
			{
				Item->WaterComponent->EnterIce(this);
			}
			else
			{
				Item->WaterComponent->EnterWater(this);
			}
		}
	}
	if (PhysicsVolume)
	{
		PhysicsVolume->SetActorEnableCollision(Mode != EWaterMode::WM_Disabled);
	}
}

void AWater::OnSetOn()
{
	if (Mode != EWaterMode::WM_Disabled)
	{
		SetMode(EWaterMode::WM_Liquid);
	}
}

void AWater::OnSetOff()
{
	if (Mode != EWaterMode::WM_Disabled)
	{
		SetMode(EWaterMode::WM_Ice);
	}
}

void AWater::NotifyActorBeginOverlap(AActor* OtherActor)
{
	AFlatActor* Item = Cast<AFlatActor>(OtherActor);
	if (Item && Item->FlatComponent->Type == EFlatType::FT_Physic && Mode == EWaterMode::WM_Liquid)
	{
		Items.AddUnique(Item);
		Item->WaterComponent->EnterWater(this);
	}
}

void AWater::NotifyActorEndOverlap(AActor* OtherActor)
{
	AFlatActor* Item = Cast<AFlatActor>(OtherActor);
	if (Item && Item->FlatComponent->Type == EFlatType::FT_Physic && Mode == EWaterMode::WM_Liquid)
	{
		Item->WaterComponent->LeaveWater(this);
		Items.Remove(Item);
	}
}

void AWater::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bItemsFound)
	{
		bItemsFound = 1;
		const FBox Box = GetRootPrimitive()->Bounds.GetBox();
		for (TObjectIterator<AFlatActor> It; It; ++It)
		{
			AFlatActor* Item = *It;
			if (Item->IsActorInitialized() && !Item->IsPendingKill() && Item->IsValidLowLevel()
				&& Item->GetRootPrimitive() && Item->GetRootPrimitive()->IsSimulatingPhysics()
				&& Box.Intersect(Item->GetRootPrimitive()->Bounds.GetBox()))
			{
				Items.AddUnique(Item);
				if (Mode == EWaterMode::WM_Liquid)
				{
					Item->WaterComponent->EnterWater(this);
				}
				else if (Mode == EWaterMode::WM_Ice)
				{
					Item->WaterComponent->EnterIce(this);
				}
			}
		}
	}
}
