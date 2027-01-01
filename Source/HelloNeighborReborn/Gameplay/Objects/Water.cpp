#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Water.h"
#include "HelloNeighborRebornGameMode.h"
#include "UObject/ConstructorHelpers.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"

AWater::AWater()
{
	PrimaryActorTick.bCanEverTick = true;
	CubeComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxComponent"));
	RootComponent = CubeComponent;
	ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("StaticMesh'/Engine/EngineMeshes/cube.cube'"));
	CubeComponent->SetStaticMesh(CubeMesh.Object);
	CubeComponent->bGenerateOverlapEvents = true;
	Mode = EWaterMode::WM_Liquid;
}

// The physics volume of the water is the one centered on it (within 50 units), off with the water; the objects in the
// water at the start are found at the first Tick (once the level's actors are initialized), the others by overlaps;
// restoring the level forgets them (they are found again by their overlaps)
void AWater::BeginPlay()
{
	AElectric::BeginPlay();
	pPhysicsVolume = NULL;
	for (TGameObjectIterator<APhysicsVolume> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			FVector vOffset = It->GetRootComponent()->Bounds.GetBox().GetCenter() - GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
			if (vOffset.Size() < 50.0f)
			{
				pPhysicsVolume = *It;
				break;
			}
		}
	}
	check(pPhysicsVolume != NULL);
	m_bTicked = false;
	SetMode(Mode);
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRestoreLevel.AddUObject(this, &AWater::Refresh);
	}
}

void AWater::Tick(float DeltaSeconds)
{
	AElectric::Tick(DeltaSeconds);
	if (!m_bTicked)
	{
		m_bTicked = true;
		for (TGameObjectIterator<AFlatActor> It; It; ++It)
		{
			if (It->IsActorInitialized() && !It->IsPendingKill() && It->IsValidLowLevel() && It->GetPrimitiveComponent()->IsSimulatingPhysics() && GetPrimitiveComponent()->Bounds.GetBox().Intersect(It->GetPrimitiveComponent()->Bounds.GetBox()))
			{
				m_Objects.AddUnique(*It);
				if (Mode == EWaterMode::WM_Liquid)
				{
					It->WaterComponent->JoinWater(this);
				}
				else if (Mode == EWaterMode::WM_Ice)
				{
					It->WaterComponent->IceEnter(this);
				}
			}
		}
	}
}

void AWater::NotifyActorBeginOverlap(AActor* OtherActor)
{
	AFlatActor* pFlat = Cast<AFlatActor>(OtherActor);
	if (pFlat && pFlat->GetFlatComponent()->Type == EFlatType::FT_Physic && Mode == EWaterMode::WM_Liquid)
	{
		m_Objects.AddUnique(pFlat);
		pFlat->WaterComponent->JoinWater(this);
	}
}

void AWater::NotifyActorEndOverlap(AActor* OtherActor)
{
	AFlatActor* pFlat = Cast<AFlatActor>(OtherActor);
	if (pFlat && pFlat->GetFlatComponent()->Type == EFlatType::FT_Physic && Mode == EWaterMode::WM_Liquid)
	{
		pFlat->WaterComponent->LeaveWater(this);
		m_Objects.Remove(pFlat);
	}
}

void AWater::SetMode(EWaterMode NewMode)
{
	Mode = NewMode;
	if (NewMode == EWaterMode::WM_Liquid)
	{
		CubeComponent->SetCollisionProfileName(TEXT("OverlapAll"));
		CubeComponent->SetMaterial(0, WaterMaterial);
		CubeComponent->SetVisibility(true);
		for (int32 i = 0; i < m_Objects.Num(); i++)
		{
			m_Objects[i]->WaterComponent->JoinWater(this);
		}
	}
	else if (NewMode == EWaterMode::WM_Ice)
	{
		CubeComponent->SetCollisionProfileName(TEXT("BlockAll"));
		CubeComponent->SetMaterial(0, IceMaterial);
		CubeComponent->SetVisibility(true);
		for (int32 i = 0; i < m_Objects.Num(); i++)
		{
			m_Objects[i]->WaterComponent->IceEnter(this);
		}
	}
	else
	{
		CubeComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CubeComponent->SetVisibility(false);
		for (int32 i = 0; i < m_Objects.Num(); i++)
		{
			m_Objects[i]->WaterComponent->LeaveWater(this);
			m_Objects[i]->WaterComponent->IceExit(this);
		}
	}
	if (pPhysicsVolume)
	{
		pPhysicsVolume->SetActorEnableCollision(NewMode != EWaterMode::WM_Disabled);
	}
}

void AWater::Refresh()
{
	m_Objects.SetNum(0);
}
