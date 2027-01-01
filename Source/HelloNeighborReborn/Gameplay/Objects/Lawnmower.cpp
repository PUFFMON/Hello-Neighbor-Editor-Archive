#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lawnmower.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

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
	Wheel1->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Wheel1->SetCanEverAffectNavigation(false);
	Wheel1->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Wheel2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel2"));
	Wheel2->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Wheel2->SetCanEverAffectNavigation(false);
	Wheel2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Wheel3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel3"));
	Wheel3->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Wheel3->SetCanEverAffectNavigation(false);
	Wheel3->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Wheel4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel4"));
	Wheel4->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Wheel4->SetCanEverAffectNavigation(false);
	Wheel4->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Knife = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Knife"));
	Knife->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Knife->SetCanEverAffectNavigation(false);
	Knife->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ALawnmower::OnBeginInteract);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ALawnmower::OnEndInteract);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ALawnmower::OnAction);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ALawnmower::BeginPlay()
{
	Super::BeginPlay();
}

void ALawnmower::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	FRotator Rotation = GetActorRotation();
	if (InteractiveComponent->bInteract)
	{
		// on the ground and upright: rolls forward
		if (FlatComponent->Mode == EFlatMode::FM_Free)
		{
			FBox Box = GetPrimitiveComponent()->Bounds.GetBox();
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			FVector Start = Box.GetCenter();
			FVector End = Start - FVector(0.0f, 0.0f, Box.GetExtent().Z * 1.1f);
			if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_PhysicsBody, Params))
			{
				if (FMath::Abs(UFlatStatics::DiffAngle(Rotation.Pitch, 0.0f)) < 20.0f && FMath::Abs(UFlatStatics::DiffAngle(Rotation.Roll, 0.0f)) < 20.0f)
				{
					GetPrimitiveComponent()->SetPhysicsLinearVelocity(FRotator(0.0f, Rotation.Yaw + 90.0f, 0.0f).Vector() * 50.0f);
				}
			}
		}
		float fAngle = DeltaSeconds * 180.0f;
		UStaticMeshComponent* Wheels[4] = { Wheel1, Wheel2, Wheel3, Wheel4 };
		for (int32 i = 0; i < 4; i++)
		{
			FRotator WheelRotation = Wheels[i]->GetRelativeTransform().Rotator();
			WheelRotation.Roll += (i < 2 ? 1.0f : -1.0f) * fAngle;
			Wheels[i]->SetRelativeRotation(WheelRotation);
		}
		FRotator KnifeRotation = Knife->GetRelativeTransform().Rotator();
		KnifeRotation.Yaw += DeltaSeconds * 1440.0f;
		Knife->SetRelativeRotation(KnifeRotation);
		m_fNoiseTimer -= DeltaSeconds;
		if (m_fNoiseTimer <= 0.0f)
		{
			m_fNoiseTimer = fmodf(m_fNoiseTimer, 0.5f) + 0.5f;
			UFlatStatics::PlaySound(GetWorld(), LoopSound, this, false, GetCenter(), true, GetCenter());
		}
	}
}

void ALawnmower::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	InteractiveComponent->SetIsInteract(pActor, !InteractiveComponent->bInteract);
	bool bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
	PlaySound(InteractiveComponent->bInteract ? StartSound : EndSound, true, !bBySosed, GetCenter());
}

void ALawnmower::OnBeginInteract(AActor* pActor)
{
	AudioComponent->SetSound(LoopSound.Sound);
	AudioComponent->Play();
	m_fNoiseTimer = FMath::FRand() * 0.5f;
}

void ALawnmower::OnEndInteract(AActor* pActor)
{
	AudioComponent->Stop();
}