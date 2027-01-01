#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ARadio::ARadio()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ARadio::OnAction);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ARadio::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ARadio::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ARadio::BeginPlay()
{
	AFlatActor::BeginPlay();
	AudioComponent->SetSound(Sound.Sound);
}

void ARadio::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (InteractiveComponent->bInteract && !m_bBySosed && (m_fTimer += DeltaSeconds) >= 1.0f)
	{
		PlaySound(Sound, false, true, GetCenter());
		m_fTimer = 0.0f;
	}
}

void ARadio::SetRadioState(ERadioState NewState)
{
	m_eState = NewState;
	OnChangeRadioState(NewState);
}

void ARadio::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	InteractiveComponent->SetIsInteract(pActor, !InteractiveComponent->bInteract);
}

void ARadio::OnInteractChanged(AActor* pActor)
{
	m_bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
	if (!InteractiveComponent->bInteract)
	{
		AudioComponent->Stop();
		SetRadioState(RADIO_OFF);
		return;
	}
	AudioComponent->Play();
	m_fTimer = FMath::FRand() * 0.5f;
	SetRadioState(RADIO_ON);
}
