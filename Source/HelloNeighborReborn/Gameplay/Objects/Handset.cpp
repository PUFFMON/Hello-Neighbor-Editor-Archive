#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Phone.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AHandset::AHandset()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &AHandset::OnApply);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &AHandset::OnInteract);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &AHandset::OnInteractEnd);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnModeChanged.AddUObject(this, &AHandset::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AHandset::BeginPlay()
{
	Super::BeginPlay();
	m_nState = 0;
	if (Phone)
	{
		AttachToPhone();
	}
}

void AHandset::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 2)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			m_fTimer = 0.5f;
			PlaySound(BellSound, false, true, GetCenter());
		}
	}
}

void AHandset::AttachToPhone()
{
	if (Phone)
	{
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		SetActorLocation(Phone->GetActorLocation() + Phone->GetActorRotation().RotateVector(Phone->HandsetDeltaLocation));
		SetActorRotation(Phone->GetActorRotation() + Phone->HandsetDeltaRotation);
		if (InteractiveComponent->bInteract)
		{
			InteractiveComponent->bInteract = false;
			InteractiveComponent->OnInteractEnd.ExecuteIfBound(nullptr);
		}
		m_nState = 0;
	}
}

bool AHandset::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (!pActor->GetClass()->IsChildOf<AHuman>())
	{
		return false;
	}
	APhone* pPhone = Cast<APhone>(pTarget);
	if (!pPhone)
	{
		return false;
	}
	if (pPhone != Phone)
	{
		return false;
	}
	AttachToPhone();
	return true;
}

void AHandset::OnInteract(AActor* pActor)
{
	if (!Phone || !Phone->RelationPhone || !Phone->RelationPhone->Handset || Phone->RelationPhone->Handset->m_nState != 0)
	{
		AudioComponent->SetSound(BusySound);
		m_nState = 4;
	}
	else
	{
		AudioComponent->SetSound(CallSound);
		m_nState = 1;
		Phone->RelationPhone->Handset->AudioComponent->SetSound(Phone->RelationPhone->Handset->BellSound.Sound);
		Phone->RelationPhone->Handset->AudioComponent->Play();
		Phone->RelationPhone->Handset->m_nState = 2;
		m_fTimer = FMath::FRand() * 0.5f;
	}
	AudioComponent->Play();
}

void AHandset::OnInteractEnd(AActor* pActor)
{
	if (m_nState == 1)
	{
		AudioComponent->Stop();
		Phone->RelationPhone->Handset->AudioComponent->Stop();
		Phone->RelationPhone->Handset->m_nState = 0;
		m_nState = 0;
		return;
	}
	if (m_nState == 4)
	{
		AudioComponent->Stop();
		m_nState = 0;
		return;
	}
	if (m_nState == 3)
	{
		m_nState = 0;
		Phone->RelationPhone->Handset->InteractiveComponent->bInteract = false;
		Phone->RelationPhone->Handset->m_nState = 0;
	}
}

void AHandset::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if ((NewMode == EFlatMode::FM_HumanHand || NewMode == EFlatMode::FM_SosedHand) && m_nState == 2)
	{
		m_nState = 3;
		AudioComponent->Stop();
		Phone->RelationPhone->Handset->AudioComponent->Stop();
		Phone->RelationPhone->Handset->m_nState = 3;
		Phone->RelationPhone->Handset->InteractiveComponent->bInteract = true;
	}
}