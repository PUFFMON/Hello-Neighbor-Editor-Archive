#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

AStand::AStand()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part1StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part1StaticMeshComponent"));
	Part1StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Part1StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Part2StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part2StaticMeshComponent"));
	Part2StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Part2StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Part3StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part3StaticMeshComponent"));
	Part3StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Part3StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part3StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Part3StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Part4StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part4StaticMeshComponent"));
	Part4StaticMeshComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Part4StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part4StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Part4StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AStand::OnAction);
	HelperComponent->OnTransformSave.AddUObject(this, &AStand::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AStand::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AStand::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AStand::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AStand::OnReadState);
	FlatComponent->Type = EFlatType::FT_Static;
	bPartsCollision = false;
}

void AStand::BeginPlay()
{
	m_bBySosed = false;
	if (FlatComponent->Type == EFlatType::FT_Static)
	{
		StaticMeshComponent->SetCanEverAffectNavigation(true);
	}
	Super::BeginPlay();

	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		m_rStartRotation[i] = GetPart(i)->GetRelativeTransform().Rotator();
		m_vStartLocation[i] = GetPart(i)->GetRelativeTransform().GetLocation();
		CloseInstantly(i);
	}
	if (!bPartsCollision)
	{
		for (int32 i = 0; i < GetPartsCount(); i++)
		{
			GetPart(i)->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
		}
	}
	for (int32 i = 0; i < 2; i++)
	{
		OnTransformSave(i);
	}
}

void AStand::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		if (m_eStates[i] == SPS_CLOSING)
		{
			m_fProgress[i] -= DeltaSeconds / GetPartData(i)->OpenTime;
			if (m_fProgress[i] > 0.0f)
			{
				GetPart(i)->SetRelativeRotation(FMath::Lerp(m_rStartRotation[i], m_rStartRotation[i] + GetPartData(i)->DeltaRotation, m_fProgress[i]));
				GetPart(i)->SetRelativeLocation(FMath::Lerp(m_vStartLocation[i], m_vStartLocation[i] + GetPartData(i)->DeltaLocation, m_fProgress[i]));
			}
			else
			{
				CloseInstantly(i);
			}
		}
		else if (m_eStates[i] == SPS_OPENING)
		{
			m_fProgress[i] += DeltaSeconds / GetPartData(i)->OpenTime;
			if (m_fProgress[i] < 1.0f)
			{
				GetPart(i)->SetRelativeRotation(FMath::Lerp(m_rStartRotation[i], m_rStartRotation[i] + GetPartData(i)->DeltaRotation, m_fProgress[i]));
				GetPart(i)->SetRelativeLocation(FMath::Lerp(m_vStartLocation[i], m_vStartLocation[i] + GetPartData(i)->DeltaLocation, m_fProgress[i]));
			}
			else
			{
				OpenInstantly(i);
			}
		}
	}
}

int32 AStand::GetPartsCount()
{
	if (Part1StaticMeshComponent->StaticMesh && Part2StaticMeshComponent->StaticMesh && Part3StaticMeshComponent->StaticMesh && Part4StaticMeshComponent->StaticMesh)
	{
		return 4;
	}
	if (Part1StaticMeshComponent->StaticMesh && Part2StaticMeshComponent->StaticMesh && Part3StaticMeshComponent->StaticMesh)
	{
		return 3;
	}
	if (Part1StaticMeshComponent->StaticMesh && Part2StaticMeshComponent->StaticMesh)
	{
		return 2;
	}
	if (Part1StaticMeshComponent->StaticMesh)
	{
		return 1;
	}
	return 0;
}

void AStand::Open(int32 Index)
{
	if (IsClosing(Index))
	{
		m_eStates[Index] = SPS_OPENING;
		PlaySound(GetPartData(Index)->OpenSound, true, !m_bBySosed, GetCenter());
	}
}

void AStand::Open()
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		Open(i);
	}
}

void AStand::Close(int32 Index)
{
	if (m_eStates[Index] == SPS_OPENING || m_eStates[Index] == SPS_OPEN)
	{
		m_eStates[Index] = SPS_CLOSING;
		PlaySound(GetPartData(Index)->CloseSound, true, !m_bBySosed, GetCenter());
	}
}

void AStand::Close()
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		Close(i);
	}
}

void AStand::OpenInstantly(int32 Index)
{
	m_eStates[Index] = SPS_OPEN;
	GetPart(Index)->SetRelativeRotation(m_rStartRotation[Index] + GetPartData(Index)->DeltaRotation);
	GetPart(Index)->SetRelativeLocation(m_vStartLocation[Index] + GetPartData(Index)->DeltaLocation);
	m_fProgress[Index] = 1.0f;
}

void AStand::OpenInstantly()
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		OpenInstantly(i);
	}
}

void AStand::CloseInstantly(int32 Index)
{
	m_eStates[Index] = SPS_CLOSE;
	GetPart(Index)->SetRelativeRotation(m_rStartRotation[Index]);
	GetPart(Index)->SetRelativeLocation(m_vStartLocation[Index]);
	m_fProgress[Index] = 0.0f;
}

void AStand::CloseInstantly()
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		CloseInstantly(i);
	}
}

void AStand::OnTransformSave(int32 Index)
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		m_bSavedClosed[Index][i] = IsClosing(i);
	}
}

void AStand::OnTransformSet(int32 Index, bool bInstant)
{
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		if (!bInstant)
		{
			if (!m_bSavedClosed[Index][i])
			{
				Open(i);
			}
			else
			{
				Close(i);
			}
		}
		else if (!m_bSavedClosed[Index][i])
		{
			OpenInstantly(i);
		}
		else
		{
			CloseInstantly(i);
		}
	}
}

void AStand::OnWriteState(FArchive& Ar)
{
	for (int32 n = 0; n < 2; n++)
	{
		for (int32 i = 0; i < 4; i++)
		{
			Ar << m_bSavedClosed[n][i];
		}
	}
}

void AStand::OnReadState(FArchive& Ar)
{
	for (int32 n = 0; n < 2; n++)
	{
		for (int32 i = 0; i < 4; i++)
		{
			Ar << m_bSavedClosed[n][i];
		}
	}
}

void AStand::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	m_bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
	AHuman* pHuman = Cast<AHuman>(pActor);
	for (int32 i = 0; i < GetPartsCount(); i++)
	{
		if (pComponent == GetPart(i))
		{
			if (IsClosing(i))
			{
				Open(i);
			}
			else
			{
				Close(i);
			}
			m_bBySosed = false;
			if (pHuman)
			{
				ChangeState((EChangeState)i);
			}
			return;
		}
	}
	m_bBySosed = false;
}

UStaticMeshComponent* AStand::GetPart(int32 index)
{
	check(index >= 0 && index < 4);
	if (index == 0)
		return Part1StaticMeshComponent;
	else if (index == 1)
		return Part2StaticMeshComponent;
	else if (index == 2)
		return Part3StaticMeshComponent;
	else
		return Part4StaticMeshComponent;
}

FStandPart* AStand::GetPartData(int32 index)
{
	check(index >= 0 && index < 4);
	if (index == 0)
		return &Part1Data;
	else if (index == 1)
		return &Part2Data;
	else if (index == 2)
		return &Part3Data;
	else
		return &Part4Data;
}

bool AStand::IsClosing(int32 Index)
{
	return m_eStates[Index] == SPS_CLOSING || m_eStates[Index] == SPS_CLOSE;
}

bool AStand::IsOpen(int32 Index)
{
	return m_eStates[Index] == SPS_OPEN;
}

bool AStand::IsOpen()
{
	int32 nParts = GetPartsCount();
	for (int32 i = 0; i < nParts; i++)
	{
		if (m_eStates[i] != SPS_OPEN)
		{
			return false;
		}
	}
	return true;
}

bool AStand::IsClosed()
{
	int32 nParts = GetPartsCount();
	for (int32 i = 0; i < nParts; i++)
	{
		if (m_eStates[i] != SPS_CLOSE)
		{
			return false;
		}
	}
	return true;
}

void AStand::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		for (int32 i = 0; i < GetPartsCount(); i++)
		{
			*pResult = m_bSavedClosed[Index][i] == IsClosing(i);
			if (!*pResult)
			{
				return;
			}
		}
	}
}