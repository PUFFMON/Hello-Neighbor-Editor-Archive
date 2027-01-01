// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/NavArea_Mechanic.h"

AMechanic::AMechanic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Movable;
	bAffectNavigation = true;
	ActionTime = 1.0f;
	state = ES_NONE;
}

void AMechanic::BeginPlay()
{
	Super::BeginPlay();
	Prepare();
}

void AMechanic::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_OPENING)
	{
		alpha += DeltaTime / ActionTime;
		if (alpha >= 1.0f)
		{
			OpenNow();
			return;
		}
	}
	else if (state == ES_CLOSING)
	{
		alpha -= DeltaTime / ActionTime;
		if (alpha <= 0.0f)
		{
			CloseNow();
			return;
		}
	}
	else
	{
		return;
	}
	SetActorLocation(closeLocation + DeltaLocation * alpha);
	SetActorRotation(LerpRotators(closeRotation, closeRotation + DeltaRotation, alpha));
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

float AMechanic::GetPercent()
{
	return state == ES_CLOSED ? 0.0f : state == ES_OPENED ? 1.0f : alpha;
}

void AMechanic::Open()
{
	if (state == ES_CLOSING || state == ES_CLOSED)
	{
		state = ES_OPENING;
	}
}

void AMechanic::Close()
{
	if (state == ES_OPENED || state == ES_OPENING)
	{
		state = ES_CLOSING;
	}
}

void AMechanic::OpenNow()
{
	Prepare();
	SetActorLocation(closeLocation + DeltaLocation);
	SetActorRotation(closeRotation + DeltaRotation);
	state = ES_OPENED;
	alpha = 1.0f;
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

void AMechanic::CloseNow()
{
	Prepare();
	SetActorLocation(closeLocation);
	SetActorRotation(closeRotation);
	state = ES_CLOSED;
	alpha = 0.0f;
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

bool AMechanic::IsClosed()
{
	return state == ES_CLOSED;
}

bool AMechanic::IsOpened()
{
	return state == ES_OPENED;
}

bool AMechanic::IsClosing()
{
	return state == ES_CLOSING || state == ES_CLOSED;
}

bool AMechanic::IsOpening()
{
	return state == ES_OPENED || state == ES_OPENING;
}

void AMechanic::Prepare()
{
	if (state == ES_NONE)
	{
		closeLocation = GetActorLocation();
		closeRotation = GetActorRotation();
		alpha = 0.0f;
		state = ES_CLOSED;
	}
}

bool AMechanic::IsNavigationRelevant() const
{
	return bAffectNavigation;
}

void AMechanic::GetNavigationData(FNavigationRelevantData& Data) const
{
	const FBox box = GetComponentsBoundingBox(false);
	Data.Modifiers.Add(FAreaNavModifier(box, FTransform::Identity, UNavArea_Mechanic::StaticClass()));
}

FBox AMechanic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox(false);
}
