// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Switcher.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Bullet.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ASwitcher::ASwitcher()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	PartComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PartComponent"));
	for (UStaticMeshComponent* pMesh : { StaticMeshComponent, PartComponent })
	{
		pMesh->SetCanEverAffectNavigation(false);
		pMesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
		pMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		pMesh->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	}
	PartComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Static;
	FlatComponent->OnHitDelegate.AddUObject(this, &ASwitcher::OnHit);
	Time = 0.5f;
}

void ASwitcher::BeginPlay()
{
	Super::BeginPlay();
	offTransform.Rotation = PartComponent->GetRelativeTransform().Rotator();
	offTransform.Location = PartComponent->GetRelativeTransform().GetLocation();
	if (ElectricComponent->bLocalElectricity)
	{
		OnNow();
	}
	else
	{
		OffNow();
	}
}

void ASwitcher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_OFFING)
	{
		alpha -= DeltaTime / Time;
		if (alpha <= 0.0f)
		{
			ChangeState(CS_CHANGE1);
			OffNow();
			return;
		}
	}
	else if (state == ES_ONING)
	{
		alpha += DeltaTime / Time;
		if (alpha >= 1.0f)
		{
			OnNow();
			ChangeState(CS_CHANGE1);
			return;
		}
	}
	else
	{
		return;
	}
	PartComponent->SetRelativeRotation(LerpRotators(offTransform.Rotation, offTransform.Rotation + Delta.Rotation, alpha));
	PartComponent->SetRelativeLocation(offTransform.Location + Delta.Location * alpha);
}

void ASwitcher::On()
{
	if (state == ES_OFFED || state == ES_OFFING)
	{
		state = ES_ONING;
	}
}

void ASwitcher::Off()
{
	if (state == ES_ONED || state == ES_ONING)
	{
		state = ES_OFFING;
	}
}

void ASwitcher::OnNow()
{
	state = ES_ONED;
	alpha = 1.0f;
	PartComponent->SetRelativeLocation(offTransform.Location + Delta.Location);
	PartComponent->SetRelativeRotation(offTransform.Rotation + Delta.Rotation);
	ElectricComponent->SetLocalElectricityNow(true);
}

void ASwitcher::OffNow()
{
	state = ES_OFFED;
	alpha = 0.0f;
	PartComponent->SetRelativeLocation(offTransform.Location);
	PartComponent->SetRelativeRotation(offTransform.Rotation);
	ElectricComponent->SetLocalElectricityNow(false);
}

bool ASwitcher::IsOffed()
{
	return state == ES_OFFED;
}

bool ASwitcher::IsOned()
{
	return state == ES_ONED;
}

bool ASwitcher::IsOffing()
{
	return state == ES_OFFED || state == ES_OFFING;
}

void ASwitcher::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	const bool bNotify = !(pActionMaker && pActionMaker->IsA<ASosed>());
	if (state == ES_ONED || state == ES_ONING)
	{
		PlaySound(OffSound, true, bNotify);
		Off();
	}
	else
	{
		PlaySound(OnSound, true, bNotify);
		On();
	}
}

void ASwitcher::OnHit(AActor* pObject, const FVector& normalImpulse, const FHitResult& hit)
{
	if (pObject && pObject->IsA<ABullet>())
	{
		ElectricComponent->SetLocalElectricity(!ElectricComponent->bLocalElectricity);
	}
}
