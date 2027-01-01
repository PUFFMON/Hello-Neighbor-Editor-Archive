// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Human/Human.h"

ACamera::ACamera()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	SmokeComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeComponent"));
	SmokeComponent->AttachTo(StaticMeshComponent);
	FlatComponent->Type = EFlatType::FT_Physic;
	bCamtrolOn = true;

	ElectricComponent->OnSetOn.BindUObject(this, &ACamera::UpdateMaterial);
	ElectricComponent->OnSetOff.BindUObject(this, &ACamera::UpdateMaterial);
	FlatComponent->OnCollide.AddUObject(this, &ACamera::OnCollide);
	HelperComponent->OnSaveState.AddUObject(this, &ACamera::SaveCameraState);
	HelperComponent->OnLoadState.AddUObject(this, &ACamera::LoadCameraState);
	HelperComponent->OnCompareState.AddUObject(this, &ACamera::CompareCameraState);
	HelperComponent->OnSaveGame.AddUObject(this, &ACamera::SerializeCamera);
	HelperComponent->OnLoadGame.AddUObject(this, &ACamera::SerializeCamera);
}

void ACamera::BeginPlay()
{
	Super::BeginPlay();

	State = CS_NotPlaced;
	SmokeComponent->Deactivate();
	UpdateMaterial();
	SaveCameraState(0);
	bCamtrolOn = true;
	UpdateMaterial();
}

void ACamera::UpdateMaterial()
{
	if (!MaterialOn)
	{
		MaterialOn = StaticMeshComponent->GetMaterial(1);
	}
	StaticMeshComponent->SetMaterial(1, ElectricComponent->IsPowered() && State == CS_Active && bCamtrolOn ? MaterialOn : MaterialOff);
}

void ACamera::Place(const FVector& NewDirection)
{
	Direction = FVector(NewDirection.X, NewDirection.Y, -0.2f).GetSafeNormal();
	bSeesHuman = false;
	LookTime = FMath::FRand() * 0.14f;
	SetActorRotation(FRotator(0.0f, Direction.Rotation().Yaw - 90.0f, 0.0f));
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	State = CS_Active;
	SmokeComponent->Deactivate();
	UpdateMaterial();
}

void ACamera::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (StaticMeshComponent->GetMaterial(1) != MaterialOn)
	{
		return;
	}
	LookTime += DeltaSeconds;
	if (LookTime < 0.14f)
	{
		return;
	}
	LookTime = FMath::Fmod(LookTime, 0.14f);

	if (!Human)
	{
		Human = AHuman::Get();
	}
	if (Human)
	{
		const FVector Start = GetRootPrimitive()->Bounds.Origin + Direction * 25.0f;
		if (Human->IsVisibleFrom(Start, Direction, 2000.0f, HALF_PI, HALF_PI, nullptr) > 0.5f)
		{
			if (!bSeesHuman)
			{
				bSeesHuman = true;
				PlayItemSound(this, Sound, true, true);
			}
		}
		else
		{
			bSeesHuman = false;
		}
	}
}

void ACamera::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	const AFlatActor* Item = Cast<AFlatActor>(OtherActor);
	if (Item && Item->FlatComponent->Type == EFlatType::FT_Physic && State != CS_Broken)
	{
		State = CS_Broken;
		SmokeComponent->Activate();
		UpdateMaterial();
	}
}

void ACamera::SaveCameraState(int32 Slot)
{
	SavedState[Slot] = State;
	SavedDirection[Slot] = Direction;
}

void ACamera::LoadCameraState(int32 Slot, bool bReset)
{
	switch (SavedState[Slot])
	{
	case CS_Active:
		Place(SavedDirection[Slot]);
		break;
	case CS_NotPlaced:
		State = CS_NotPlaced;
		SmokeComponent->Deactivate();
		UpdateMaterial();
		break;
	case CS_Broken:
		State = CS_Broken;
		SmokeComponent->Activate();
		UpdateMaterial();
		break;
	}
}

void ACamera::CompareCameraState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = State == SavedState[Slot] && Direction == SavedDirection[Slot];
	}
}

void ACamera::SerializeCamera(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << SavedState[Slot];
		Ar << SavedDirection[Slot];
	}
}
