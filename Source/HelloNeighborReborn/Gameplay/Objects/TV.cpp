// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ATV::ATV()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachTo(StaticMeshComponent);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ActionComponent->OnAction.BindUObject(this, &ATV::OnAction);
	ElectricComponent->OnSetOn.BindUObject(this, &ATV::OnSetOn);
	ElectricComponent->OnSetOff.BindUObject(this, &ATV::OnSetOff);
}

void ATV::BeginPlay()
{
	Super::BeginPlay();

	AudioComponent->SetSound(Sound.Sound);
	bBySosed = false;
	if (!MaterialOff)
	{
		MaterialOff = StaticMeshComponent->GetMaterial(0);
	}
}

void ATV::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	bBySosed = User && User->IsA(ASosed::StaticClass());
	ElectricComponent->bLocalElectricity = !ElectricComponent->bLocalElectricity;
	ElectricComponent->Update();
}

void ATV::OnSetOn()
{
	if (!MaterialOff)
	{
		MaterialOff = StaticMeshComponent->GetMaterial(0);
	}
	StaticMeshComponent->SetMaterial(0, MaterialOn);
	AudioComponent->Play();
	SoundTime = FMath::FRand() * 0.5f;
}

void ATV::OnSetOff()
{
	if (!MaterialOff)
	{
		MaterialOff = StaticMeshComponent->GetMaterial(0);
	}
	StaticMeshComponent->SetMaterial(0, MaterialOff);
	AudioComponent->Stop();
}

void ATV::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bBySosed && StaticMeshComponent->GetMaterial(0) == MaterialOn)
	{
		SoundTime -= DeltaSeconds;
		if (SoundTime <= 0.0f)
		{
			SoundTime = 0.5f;
			PlayItemSound(this, Sound, false, true);
		}
	}
}
