// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lawnmower.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ALawnmower::ALawnmower()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Wheel1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel1"));
	Wheel2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel2"));
	Wheel3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel3"));
	Wheel4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel4"));
	Knife = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Knife"));
	for (UStaticMeshComponent* pPart : { Wheel1, Wheel2, Wheel3, Wheel4, Knife })
	{
		pPart->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		pPart->SetCanEverAffectNavigation(false);
		pPart->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &ALawnmower::OnBeginInteract);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &ALawnmower::OnEndInteract);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ALawnmower::BeginPlay()
{
	Super::BeginPlay();
}

void ALawnmower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!InteractiveComponent->bInteract)
	{
		return;
	}
	if (FlatComponent->Mode == EFlatMode::FM_Free)
	{
		// Drives forward while it stands on its wheels.
		const FBox Box = GetPrimitiveComponent()->Bounds.GetBox();
		FHitResult hit;
		FCollisionQueryParams params;
		params.AddIgnoredActor(this);
		const FVector End = Box.GetCenter() - FVector(0.0f, 0.0f, Box.GetSize().Z * 0.55f);
		const FRotator rotation = GetActorRotation();
		if (GetWorld()->LineTraceSingleByChannel(hit, Box.GetCenter(), End, ECC_PhysicsBody, params)
			&& FMath::Abs(DiffAnglesDeg(rotation.Pitch, 0.0f)) < 20.0f && FMath::Abs(DiffAnglesDeg(rotation.Roll, 0.0f)) < 20.0f)
		{
			GetPrimitiveComponent()->SetPhysicsLinearVelocity(FRotator(0.0f, rotation.Yaw + 90.0f, 0.0f).Vector() * 50.0f);
		}
	}
	UStaticMeshComponent* wheels[] = { Wheel1, Wheel2, Wheel3, Wheel4 };
	for (int32 i = 0; i < 4; ++i)
	{
		FRotator WheelRotation = wheels[i]->GetRelativeTransform().Rotator();
		WheelRotation.Roll += DeltaTime * (i <= 1 ? 180.0f : -180.0f);
		wheels[i]->SetRelativeRotation(WheelRotation);
	}
	FRotator KnifeRotation = Knife->GetRelativeTransform().Rotator();
	KnifeRotation.Yaw += DeltaTime * 1440.0f;
	Knife->SetRelativeRotation(KnifeRotation);
	timer -= DeltaTime;
	if (timer <= 0.0f)
	{
		timer = FMath::Fmod(timer, 0.5f) + 0.5f;
		PlaySound(LoopSound, false, !GetIgnoreLoopSound());
	}
}

void ALawnmower::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	InteractiveComponent->SetInteract(pActionMaker, !InteractiveComponent->bInteract);
	const bool bNotify = !(pActionMaker && pActionMaker->IsA<ASosed>());
	PlaySound(InteractiveComponent->bInteract ? StartSound : EndSound, true, bNotify);
}

void ALawnmower::OnBeginInteract(AActor* pActionMaker)
{
	AudioComponent->SetSound(LoopSound.Sound);
	AudioComponent->Play();
	timer = RandFloat(0.5f);
}

void ALawnmower::OnEndInteract(AActor* pActionMaker)
{
	AudioComponent->Stop();
}
