// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camera.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ACamera::ACamera()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	SmokeComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeComponent"));
	SmokeComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnHitDelegate.AddUObject(this, &ACamera::OnHit);
	FlatComponent->OnChangeModeDelegate.AddUObject(this, &ACamera::OnChangeMode);
}

void ACamera::BeginPlay()
{
	Super::BeginPlay();
	pHuman = AHuman::FindHuman();
	state = ES_UNGUARDED;
	UpdateIndicator();
	SetAcceptable(true);
}

void ACamera::SetAcceptable(bool _acceptable)
{
	acceptable = _acceptable;
	UpdateIndicator();
}

void ACamera::OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit)
{
	AFlatActor* pFlat = Cast<AFlatActor>(pActor);
	if (pFlat && pFlat->FlatComponent->Type == EFlatType::FT_Physic && state != ES_CRACKED)
	{
		Crack();
	}
}

void ACamera::UpdateIndicator()
{
	Prepare();
	const bool bElectricity = ElectricComponent->IsElectricityExists();
	StaticMeshComponent->SetMaterial(1, bElectricity && state == ES_GUARDED && acceptable ? MaterialOn : MaterialOff);
	if (bElectricity && state == ES_CRACKED)
	{
		SmokeComponent->Activate(false);
	}
	else
	{
		SmokeComponent->Deactivate();
	}
}

void ACamera::Prepare()
{
	if (!MaterialOn)
	{
		MaterialOn = StaticMeshComponent->GetMaterial(1);
	}
}

void ACamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (StaticMeshComponent->GetMaterial(1) != MaterialOn)
	{
		return;
	}
	checkTime += DeltaTime;
	if (checkTime < 0.14f)
	{
		return;
	}
	checkTime = FMath::Fmod(checkTime, 0.14f);
	if (!pHuman)
	{
		pHuman = AHuman::FindHuman();
	}
	if (!pHuman)
	{
		return;
	}
	const FVector viewPoint = GetCenter() + direction * 25.0f;
	TArray<AActor*> ignoredActors;
	ignoredActors.Add(this);
	if (pHuman->CalcVisibled(viewPoint, direction, 2000.0f, 90.0f, 90.0f, &ignoredActors) > 0.5f)
	{
		if (!detected)
		{
			detected = true;
			PlaySound(Sound, true, true, pHuman->GetActorLocation());
		}
	}
	else
	{
		detected = false;
	}
}

void ACamera::GuardPoint(const FVector& targetPoint)
{
	GuardDirection((targetPoint - GetActorLocation()).GetSafeNormal());
}

void ACamera::GuardDirection(const FVector& _direction)
{
	direction = _direction;
	direction.Z = -0.2f;
	checkTime = RandFloat(0.14f);
	FRotator rotation = direction.Rotation();
	rotation.Roll = 0.0f;
	rotation.Pitch = 0.0f;
	rotation.Yaw -= 90.0f;
	SetActorRotation(rotation);
	Reguard();
}

void ACamera::Crack()
{
	state = ES_CRACKED;
	UpdateIndicator();
}

void ACamera::Reguard()
{
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	state = ES_GUARDED;
	ElectricComponent->SetLocalElectricity(true);
	UpdateIndicator();
}

void ACamera::Unguard()
{
	state = ES_UNGUARDED;
	UpdateIndicator();
}

void ACamera::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (ElectricComponent->HasElectricity() && newMode != EFlatMode::FM_Fixed)
	{
		ElectricComponent->SetLocalElectricity(false);
	}
}
