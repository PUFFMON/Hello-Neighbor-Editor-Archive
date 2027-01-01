// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stand.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

AStand::AStand()
{
	Part1Data.OpenTime = 0.5f;
	Part2Data.OpenTime = 0.5f;
	Part3Data.OpenTime = 0.5f;
	Part4Data.OpenTime = 0.5f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part1StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part1StaticMeshComponent"));
	Part2StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part2StaticMeshComponent"));
	Part3StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part3StaticMeshComponent"));
	Part4StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part4StaticMeshComponent"));
	UStaticMeshComponent* const Parts[] = { Part1StaticMeshComponent, Part2StaticMeshComponent, Part3StaticMeshComponent, Part4StaticMeshComponent };
	for (UStaticMeshComponent* pPart : Parts)
	{
		pPart->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		pPart->SetCanEverAffectNavigation(false);
		pPart->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
		pPart->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	}
	FlatComponent->Type = EFlatType::FT_Static;
	bPartsCollision = false;
}

void AStand::BeginPlay()
{
	changedBySosed = false;
	if (FlatComponent->Type == EFlatType::FT_Static)
	{
		StaticMeshComponent->SetCanEverAffectNavigation(true);
	}
	Super::BeginPlay();
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		const FTransform Relative = GetPartComponent(i)->GetRelativeTransform();
		closeRotation[i] = Relative.Rotator();
		closeLocation[i] = Relative.GetLocation();
		CloseNow(i);
	}
	if (!bPartsCollision)
	{
		for (int32 i = 0; i < GetPartsCount(); ++i)
		{
			GetPartComponent(i)->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
		}
	}
}

void AStand::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		if (state[i] == ES_CLOSING)
		{
			alpha[i] -= DeltaTime / GetPartData(i).OpenTime;
			if (alpha[i] <= 0.0f)
			{
				CloseNow(i);
				continue;
			}
		}
		else if (state[i] == ES_OPENING)
		{
			alpha[i] += DeltaTime / GetPartData(i).OpenTime;
			if (alpha[i] >= 1.0f)
			{
				OpenNow(i);
				continue;
			}
		}
		else
		{
			continue;
		}
		const FStandPart& Data = GetPartData(i);
		UStaticMeshComponent* pPart = GetPartComponent(i);
		pPart->SetRelativeRotation(FMath::Lerp(closeRotation[i], closeRotation[i] + Data.DeltaRotation, alpha[i]));
		pPart->SetRelativeLocation(FMath::Lerp(closeLocation[i], closeLocation[i] + Data.DeltaLocation, alpha[i]));
	}
}

const FRotator& AStand::GetCloseRotation(int32 index)
{
	return closeRotation[index];
}

void AStand::CloseNow(int32 index)
{
	state[index] = ES_CLOSED;
	alpha[index] = 0.0f;
	GetPartComponent(index)->SetRelativeRotation(closeRotation[index]);
	GetPartComponent(index)->SetRelativeLocation(closeLocation[index]);
}

void AStand::OpenNow(int32 index)
{
	state[index] = ES_OPENED;
	alpha[index] = 1.0f;
	const FStandPart& Data = GetPartData(index);
	GetPartComponent(index)->SetRelativeRotation(closeRotation[index] + Data.DeltaRotation);
	GetPartComponent(index)->SetRelativeLocation(closeLocation[index] + Data.DeltaLocation);
}

void AStand::Close(int32 index)
{
	if (state[index] == ES_OPENING || state[index] == ES_OPENED)
	{
		state[index] = ES_CLOSING;
		PlaySound(GetPartData(index).CloseSound, true, !changedBySosed);
	}
}

void AStand::Open(int32 index)
{
	if (state[index] == ES_CLOSING || state[index] == ES_CLOSED)
	{
		state[index] = ES_OPENING;
		PlaySound(GetPartData(index).OpenSound, true, !changedBySosed);
	}
}

bool AStand::IsOpened(int32 index) const
{
	return state[index] == ES_OPENED;
}

bool AStand::IsClosed(int32 index) const
{
	return state[index] == ES_CLOSED;
}

bool AStand::IsOpening(int32 index)
{
	return state[index] == ES_OPENING || state[index] == ES_OPENED;
}

bool AStand::IsClosing(int32 index)
{
	return state[index] == ES_CLOSING || state[index] == ES_CLOSED;
}

bool AStand::IsOpening()
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		if (IsOpening(i))
		{
			return true;
		}
	}
	return false;
}

void AStand::CloseNow()
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		CloseNow(i);
	}
}

void AStand::OpenNow()
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		OpenNow(i);
	}
}

void AStand::Close()
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		Close(i);
	}
}

void AStand::Open()
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		Open(i);
	}
}

bool AStand::IsOpened() const
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		if (!IsOpened(i))
		{
			return false;
		}
	}
	return true;
}

bool AStand::IsClosed() const
{
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		if (!IsClosed(i))
		{
			return false;
		}
	}
	return true;
}

int32 AStand::GetPartsCount() const
{
	// Parts are used in order: a missing mesh ends the list.
	if (!Part1StaticMeshComponent->GetStaticMesh())
	{
		return 0;
	}
	if (!Part2StaticMeshComponent->GetStaticMesh())
	{
		return 1;
	}
	if (!Part3StaticMeshComponent->GetStaticMesh())
	{
		return 2;
	}
	return Part4StaticMeshComponent->GetStaticMesh() ? 4 : 3;
}

UStaticMeshComponent* AStand::GetPartComponent(int32 index)
{
	check(index >= 0 && index < 4);
	switch (index)
	{
	case 0:
		return Part1StaticMeshComponent;
	case 1:
		return Part2StaticMeshComponent;
	case 2:
		return Part3StaticMeshComponent;
	default:
		return Part4StaticMeshComponent;
	}
}

const FStandPart& AStand::GetPartData(int32 index)
{
	check(index >= 0 && index < 4);
	switch (index)
	{
	case 0:
		return Part1Data;
	case 1:
		return Part2Data;
	case 2:
		return Part3Data;
	default:
		return Part4Data;
	}
}

void AStand::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	changedBySosed = Cast<ASosed>(pActionMaker) != nullptr;
	for (int32 i = 0; i < GetPartsCount(); ++i)
	{
		if (SpecialComponent == GetPartComponent(i))
		{
			if (IsClosing(i))
			{
				Open(i);
			}
			else
			{
				Close(i);
			}
			if (Cast<AHuman>(pActionMaker))
			{
				ChangeState((EChangeState)i);
			}
			break;
		}
	}
	changedBySosed = false;
}
