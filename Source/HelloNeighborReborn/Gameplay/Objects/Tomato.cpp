#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tomato.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

ATomato::ATomato()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->OnFlatHit.AddUObject(this, &ATomato::OnHit);
	FlatComponent->Type = EFlatType::FT_Physic;
	HelperComponent->OnTransformSave.AddUObject(this, &ATomato::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ATomato::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ATomato::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ATomato::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ATomato::OnReadState);
	bTrash = false;
}

void ATomato::BeginPlay()
{
	AFlatActor::BeginPlay();
	FindComponentByClass<UHelperComponent>()->TransformSave(0);
}

void ATomato::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
}

void ATomato::OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit)
{
	AHuman* pHuman = Cast<AHuman>(pOther);
	if (pHuman)
	{
		UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(RootComponent);
		if (NormalImpulse.Size() / pPrimitive->GetBodyInstance()->GetBodyMass() < 100.0f)
		{
			return;
		}
		// splashes the player's eyes
		pHuman->m_vEffectColor = FVector(1.0f, 0.7f, 0.7f);
		pHuman->m_bEffectStarted = false;
		pHuman->m_nEffect = 1;
		pHuman->m_fEffectTime = 3.0f;
		pHuman->m_fEffectAlpha = 0.25f;
		FlatComponent->SetMode(EFlatMode::FM_Delete);
	}
	else
	{
		UPrimitiveComponent* pOtherPrimitive = Cast<UPrimitiveComponent>(pOther->GetRootComponent());
		if (!pOtherPrimitive || pOtherPrimitive->Mobility != EComponentMobility::Static)
		{
			return;
		}
		UPrimitiveComponent* pPrimitive = GetPrimitiveComponent();
		if (NormalImpulse.Size() * (1.0f / pPrimitive->GetBodyInstance()->GetBodyMass()) <= 100.0f)
		{
			return;
		}
		bTrash = true;
		StaticMeshComponent->SetStaticMesh(TrashMesh);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
}

void ATomato::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedTrash[Index] == bTrash;
	}
}

void ATomato::OnTransformSave(int32 Index)
{
	m_bSavedTrash[Index] = bTrash;
}

void ATomato::OnTransformSet(int32 Index, bool bInstant)
{
	bTrash = m_bSavedTrash[Index];
	StaticMeshComponent->SetStaticMesh(bTrash ? TrashMesh : TomatoMesh);
}

void ATomato::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedTrash[i];
	}
}

void ATomato::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedTrash[i];
	}
}
