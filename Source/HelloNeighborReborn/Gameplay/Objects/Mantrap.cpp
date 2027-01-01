// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

AMantrap::AMantrap()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ActionComponent->OnAction.BindUObject(this, &AMantrap::OnAction);
	FlatComponent->OnCollide.AddUObject(this, &AMantrap::OnCollide);
	HelperComponent->OnSaveState.AddUObject(this, &AMantrap::SaveMantrapState);
	HelperComponent->OnLoadState.AddUObject(this, &AMantrap::LoadMantrapState);
	HelperComponent->OnCompareState.AddUObject(this, &AMantrap::CompareMantrapState);
	HelperComponent->OnSaveGame.AddUObject(this, &AMantrap::SerializeMantrap);
	HelperComponent->OnLoadGame.AddUObject(this, &AMantrap::SerializeMantrap);
}

void AMantrap::BeginPlay()
{
	Super::BeginPlay();

	ActivateStaticMesh = StaticMeshComponent->StaticMesh;
	bSprung = 1;
	StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
	FlatComponent->SetMode(EFlatMode::FM_Free);
	SaveMantrapState(0);
	Human = AHuman::Get();
	Sosed = ASosed::Get();
}

void AMantrap::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bSprung)
	{
		if (Human && IsStandingOn(Human))
		{
			Human->Trap(this);
		}
		else if (Sosed && Host == EMantrapHost::MH_Human && IsStandingOn(Sosed))
		{
			Sosed->StepInTrap(this);
		}
	}
}

bool AMantrap::IsStandingOn(const ACharacter* Character) const
{
	const FVector Location = Character->GetActorLocation();
	const float HalfHeight = Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FBoxSphereBounds Bounds = GetRootPrimitive()->Bounds;
	return Bounds.Origin.Z - Bounds.BoxExtent.Z < Location.Z + HalfHeight
		&& Bounds.Origin.Z + Bounds.BoxExtent.Z > Location.Z - HalfHeight - 5.0f
		&& (Location - GetActorLocation()).Size2D() < 50.0f;
}

void AMantrap::Arm(EMantrapHost NewHost)
{
	Host = NewHost;
	bSprung = 0;
	StaticMeshComponent->SetStaticMesh(ActivateStaticMesh);
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
}

void AMantrap::Spring()
{
	StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
	bSprung = 1;
	PlayItemSound(this, Sound, true, Host == EMantrapHost::MH_Sosed);
}

void AMantrap::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	if (bSprung)
	{
		Arm(EMantrapHost::MH_Human);
		return;
	}

	// Touching an armed trap catches the player
	AHuman* Player = AHuman::Get();
	if (Player)
	{
		Player->Trap(this);
	}
	else
	{
		Spring();
	}
}

void AMantrap::OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit)
{
	const AFlatActor* Item = Cast<AFlatActor>(OtherActor);
	if (!bSprung && Item && Item->FlatComponent->Type == EFlatType::FT_Physic)
	{
		Spring();
	}
}

void AMantrap::SaveMantrapState(int32 Slot)
{
	SavedHost[Slot] = Host;
	bSavedArmed[Slot] = !bSprung;
}

void AMantrap::LoadMantrapState(int32 Slot, bool bReset)
{
	if (bSavedArmed[Slot])
	{
		Arm(SavedHost[Slot]);
	}
	else
	{
		bSprung = 1;
		StaticMeshComponent->SetStaticMesh(DefuseStaticMesh);
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void AMantrap::CompareMantrapState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = bSavedArmed[Slot] == !bSprung;
	}
}

void AMantrap::SerializeMantrap(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		Ar << bSavedArmed[Slot];
		int32 HostValue = (int32)SavedHost[Slot];
		Ar << HostValue;
		SavedHost[Slot] = (EMantrapHost)HostValue;
	}
}
