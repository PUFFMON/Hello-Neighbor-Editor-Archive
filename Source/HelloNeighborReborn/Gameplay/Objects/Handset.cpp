// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Phone.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AHandset::AHandset()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachTo(StaticMeshComponent);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &AHandset::OnApply);
	InteractiveComponent->OnInteractOn.BindUObject(this, &AHandset::OnInteractOn);
	InteractiveComponent->OnInteractOff.BindUObject(this, &AHandset::OnInteractOff);
	FlatComponent->OnModeChanged.AddUObject(this, &AHandset::OnModeChanged);
}

void AHandset::BeginPlay()
{
	Super::BeginPlay();

	State = HS_Idle;
	if (Phone)
	{
		HangUp();
	}
}

AHandset* AHandset::GetOtherHandset() const
{
	return Phone && Phone->RelationPhone ? Phone->RelationPhone->Handset : nullptr;
}

void AHandset::HangUp()
{
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	PlaceOn(Phone, Phone->HandsetDeltaLocation, Phone->HandsetDeltaRotation, true);
	InteractiveComponent->SetInteract(nullptr, false);
	State = HS_Idle;
}

bool AHandset::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	if (User && User->IsA(AHuman::StaticClass()) && HitActor && HitActor->IsA(APhone::StaticClass()) && HitActor == Phone)
	{
		HangUp();
		return true;
	}
	return false;
}

void AHandset::OnInteractOn(AActor* User)
{
	AHandset* Other = GetOtherHandset();
	if (Other && Other->State == HS_Idle)
	{
		AudioComponent->SetSound(CallSound);
		State = HS_Calling;
		Other->AudioComponent->SetSound(Other->BellSound.Sound);
		Other->AudioComponent->Play();
		Other->State = HS_Ringing;
		Other->SoundTime = FMath::FRand() * 0.5f;
	}
	else
	{
		AudioComponent->SetSound(BusySound);
		State = HS_Busy;
	}
	AudioComponent->Play();
}

void AHandset::OnInteractOff(AActor* User)
{
	AHandset* Other = GetOtherHandset();
	switch (State)
	{
	case HS_Calling:
		AudioComponent->Stop();
		State = HS_Idle;
		if (Other)
		{
			Other->AudioComponent->Stop();
			Other->State = HS_Idle;
		}
		break;
	case HS_Busy:
		AudioComponent->Stop();
		State = HS_Idle;
		break;
	case HS_Talking:
		State = HS_Idle;
		if (Other)
		{
			Other->InteractiveComponent->bInteract = false;
			Other->State = HS_Idle;
		}
		break;
	}
}

void AHandset::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == HS_Ringing)
	{
		SoundTime -= DeltaSeconds;
		if (SoundTime <= 0.0f)
		{
			SoundTime = 0.5f;
			PlayItemSound(this, BellSound, false, true);
		}
	}
}

void AHandset::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	// Picked up while it rings
	if ((NewMode == EFlatMode::FM_HandleHuman || NewMode == EFlatMode::FM_HandleSosed) && State == HS_Ringing)
	{
		State = HS_Talking;
		AudioComponent->Stop();
		InteractiveComponent->bInteract = true;
		AHandset* Other = GetOtherHandset();
		if (Other)
		{
			Other->AudioComponent->Stop();
			Other->State = HS_Talking;
			Other->InteractiveComponent->bInteract = true;
		}
	}
}
