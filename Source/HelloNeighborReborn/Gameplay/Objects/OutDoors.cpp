// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/NavArea_Elevator.h"

static void BlockCharacters(UPrimitiveComponent* pComponent)
{
	pComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	pComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	pComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
}

AOutDoors::AOutDoors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	BlockCharacters(StaticMeshComponent);
	Door1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door1Component"));
	BlockCharacters(Door1Component);
	Door1Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Door2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door2Component"));
	BlockCharacters(Door2Component);
	Door2Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AOutDoors::BeginPlay()
{
	Super::BeginPlay();
	door1CloseLocation = Door1Component->GetRelativeTransform().GetLocation();
	door2CloseLocation = Door2Component->GetRelativeTransform().GetLocation();
	alpha = 1.0f;
	state = ES_CLOSED;
	pLinkProxy = nullptr;
	UpdatePathProxys();
}

void AOutDoors::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_CLOSING)
	{
		alpha += DeltaTime;
		if (alpha >= 1.0f)
		{
			alpha = 1.0f;
			state = ES_CLOSED;
		}
	}
	else if (state == ES_OPENING)
	{
		alpha -= DeltaTime;
		if (alpha <= 0.0f)
		{
			alpha = 0.0f;
			state = ES_OPENED;
		}
	}
	else
	{
		return;
	}
	Door1Component->SetRelativeLocation(door1CloseLocation + Door1OpenDelta * (1.0f - alpha));
	Door2Component->SetRelativeLocation(door2CloseLocation + Door2OpenDelta * (1.0f - alpha));
	if (state == ES_OPENED)
	{
		UpdatePathProxys();
	}
}

void AOutDoors::UpdatePathProxys()
{
	if (state == ES_OPENED)
	{
		if (pLinkProxy)
		{
			return;
		}
		const FVector Forward = GetActorRotation().Vector();
		const FVector Center = StaticMeshComponent->Bounds.GetBox().GetCenter();
		FCollisionQueryParams params;
		FHitResult hit;
		const FVector Start = Center + Forward * 100.0f;
		if (GetWorld()->LineTraceSingleByChannel(hit, Start, Start - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody, params))
		{
			pLinkProxy = GetWorld()->SpawnActor<ANavLinkProxy>();
			pLinkProxy->GetRootComponent()->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
			// The middle of the door way, on its floor.
			FBox Box = StaticMeshComponent->Bounds.GetBox();
			for (int32 i = 0; i < 3; ++i)
			{
				Box.Min[i] = FMath::Min(Door1Component->Bounds.GetBox().Min[i], Box.Min[i]);
				Box.Max[i] = FMath::Max(Door1Component->Bounds.GetBox().Max[i], Box.Max[i]);
				Box.Min[i] = FMath::Min(Door2Component->Bounds.GetBox().Min[i], Box.Min[i]);
				Box.Max[i] = FMath::Max(Door2Component->Bounds.GetBox().Max[i], Box.Max[i]);
			}
			const FVector Point((Box.Min.X + Box.Max.X) * 0.5f, (Box.Min.Y + Box.Max.Y) * 0.5f, Box.Min.Z);
			pLinkProxy->SetActorRelativeLocation(StaticMeshComponent->ComponentToWorld.InverseTransformPosition(Point));
			pLinkProxy->PointLinks[0].Left = FVector(0.0f, -60.0f, 15.0f);
			pLinkProxy->PointLinks[0].Right = FVector(0.0f, 60.0f, 15.0f);
		}
	}
	else if (pLinkProxy)
	{
		pLinkProxy->Destroy();
		pLinkProxy = nullptr;
	}
}

void AOutDoors::Open()
{
	if (state == ES_CLOSED || state == ES_CLOSING)
	{
		state = ES_OPENING;
	}
}

void AOutDoors::Close()
{
	if (state == ES_OPENED || state == ES_OPENING)
	{
		state = ES_CLOSING;
	}
}

bool AOutDoors::IsClosed()
{
	return state == ES_CLOSED;
}

bool AOutDoors::IsOpened()
{
	return state == ES_OPENED;
}

bool AOutDoors::IsOpening()
{
	return state == ES_OPENING;
}

bool AOutDoors::IsClosing()
{
	return state == ES_CLOSING;
}
