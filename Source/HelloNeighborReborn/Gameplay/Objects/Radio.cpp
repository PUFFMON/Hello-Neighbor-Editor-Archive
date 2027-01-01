// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Radio.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ARadio::ARadio()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &ARadio::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &ARadio::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ARadio::BeginPlay()
{
	Super::BeginPlay();
	AudioComponent->SetSound(Sound.Sound);
}

void ARadio::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (InteractiveComponent->bInteract && !switchBySosed)
	{
		repeatSoundTimer += DeltaTime;
		if (repeatSoundTimer >= 1.0f)
		{
			PlaySound(Sound, false, true);
			repeatSoundTimer = 0.0f;
		}
	}
}

void ARadio::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	InteractiveComponent->SetInteract(pActionMaker, !InteractiveComponent->bInteract);
	Super::OnAction(pActionMaker, SpecialComponent);
}

void ARadio::OnInteractChange(AActor* pInteractMaker)
{
	switchBySosed = pInteractMaker && pInteractMaker->IsA<ASosed>();
	if (InteractiveComponent->bInteract)
	{
		AudioComponent->Play();
		repeatSoundTimer = RandFloat(0.5f);
		SetRadioState(ERadioState::RADIO_ON);
	}
	else
	{
		AudioComponent->Stop();
		SetRadioState(ERadioState::RADIO_OFF);
	}
}

void ARadio::SetRadioState(ERadioState NewState)
{
	m_eState = NewState;
	OnChangeRadioState(NewState);
}
