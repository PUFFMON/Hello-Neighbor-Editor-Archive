#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

AMantrap::AMantrap()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AMantrap::OnAction);
	HelperComponent->OnTransformSave.AddUObject(this, &AMantrap::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AMantrap::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AMantrap::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AMantrap::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AMantrap::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnFlatHit.AddUObject(this, &AMantrap::OnHit);
}

void AMantrap::BeginPlay()
{
	AFlatActor::BeginPlay();
	ActivateStaticMesh = StaticMeshComponent->StaticMesh;
	m_nState = 1;
	StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
	OnTransformSave(0);
	m_pHuman = AHuman::FindHuman();
	m_pSosed = ASosed::FindSosed();
}

void AMantrap::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
}

void AMantrap::CloseTrap()
{
	StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
	m_nState = 1;
	PlaySound(Sound, true, !m_nByHuman, GetCenter());
}

void AMantrap::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (m_nState == 1)
	{
		m_nByHuman = 1;
		m_nState = 0;
		StaticMeshComponent->SetStaticMesh(ActivateStaticMesh);
	}
}

void AMantrap::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (m_nState == 0 && pOther)
	{
		AFlatActor* pFlat = Cast<AFlatActor>(pOther);
		if (pFlat && pFlat->FlatComponent->Type == EFlatType::FT_Physic && pFlat->IsFlying())
		{
			CloseTrap();
		}
	}
}

void AMantrap::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedSet[Index] == (m_nState == 0);
	}
}

void AMantrap::OnTransformSave(int32 Index)
{
	m_nSavedByHuman[Index] = m_nByHuman;
	m_bSavedSet[Index] = m_nState == 0;
}

void AMantrap::OnTransformSet(int32 Index, bool bInstant)
{
	if (m_bSavedSet[Index])
	{
		m_nByHuman = m_nSavedByHuman[Index];
		m_nState = 0;
		StaticMeshComponent->SetStaticMesh(ActivateStaticMesh);
	}
	else
	{
		m_nState = 1;
		StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
	}
}

void AMantrap::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedSet[i];
		int32 nByHuman = m_nSavedByHuman[i];
		Ar << nByHuman;
	}
}

void AMantrap::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedSet[i];
		int32 nByHuman;
		Ar << nByHuman;
		m_nSavedByHuman[i] = (uint8)nByHuman;
	}
}
