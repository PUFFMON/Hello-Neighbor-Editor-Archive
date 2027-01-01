// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Water.h"
#include "Framework/Util.h"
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

void AWater::BeginPlay()
{
	Super::BeginPlay();
	pPhysicsVolume = nullptr;
	for (TObjectIterator<APhysicsVolume> It; It; ++It)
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
	firstCheck = false;
	SetMode(Mode);
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRefreshDelegate.AddUObject(this, &AWater::Refresh);
	}
}

void AWater::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!firstCheck)
	{
		firstCheck = true;
		for (TObjectIterator<AFlatActor> It; It; ++It)
		{
			if (It->IsActorInitialized() && !It->IsPendingKill() && It->IsValidLowLevel() && It->GetPrimitiveComponent()->IsSimulatingPhysics() && GetPrimitiveComponent()->Bounds.GetBox().Intersect(It->GetPrimitiveComponent()->Bounds.GetBox()))
			{
				swimmings.AddUnique(*It);
				if (Mode == EWaterMode::WM_Liquid)
				{
					It->WaterComponent->LiquidBegin(this);
				}
				else if (Mode == EWaterMode::WM_Ice)
				{
					It->WaterComponent->IceBegin(this);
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
		swimmings.AddUnique(pFlat);
		pFlat->WaterComponent->LiquidBegin(this);
	}
}

void AWater::NotifyActorEndOverlap(AActor* OtherActor)
{
	AFlatActor* pFlat = Cast<AFlatActor>(OtherActor);
	if (pFlat && pFlat->GetFlatComponent()->Type == EFlatType::FT_Physic && Mode == EWaterMode::WM_Liquid)
	{
		pFlat->WaterComponent->LiquidEnd(this);
		swimmings.Remove(pFlat);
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
		for (int32 i = 0; i < swimmings.Num(); i++)
		{
			swimmings[i]->WaterComponent->LiquidBegin(this);
		}
	}
	else if (NewMode == EWaterMode::WM_Ice)
	{
		CubeComponent->SetCollisionProfileName(TEXT("BlockAll"));
		CubeComponent->SetMaterial(0, IceMaterial);
		CubeComponent->SetVisibility(true);
		for (int32 i = 0; i < swimmings.Num(); i++)
		{
			swimmings[i]->WaterComponent->IceBegin(this);
		}
	}
	else
	{
		CubeComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CubeComponent->SetVisibility(false);
		for (int32 i = 0; i < swimmings.Num(); i++)
		{
			swimmings[i]->WaterComponent->LiquidEnd(this);
			swimmings[i]->WaterComponent->IceEnd(this);
		}
	}
	if (pPhysicsVolume)
	{
		pPhysicsVolume->SetActorEnableCollision(NewMode != EWaterMode::WM_Disabled);
	}
}

void AWater::Refresh()
{
	swimmings.SetNum(0);
}

void AWater::ElectricityOn()
{
}

void AWater::ElectricityOff()
{
}

#if WITH_EDITOR
void AWater::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("Mode"))
	{
		SetMode(Mode);
	}
	Super::PostEditChangeProperty(e);
}

#endif
