// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Firework.h"
#include "Framework/Util.h"

AFirework::AFirework()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	DelayTime = 5.0f;
	StunTime = 5.0f;
	Radius = 500.0f;
}

void AFirework::BeginPlay()
{
	Super::BeginPlay();
	pSparksComponent = nullptr;
	timer = -1.0f;
}

void AFirework::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (timer <= 0.0f)
	{
		return;
	}
	timer -= DeltaTime;
	if (timer > 0.0f)
	{
		return;
	}
	ASosed* pSosed = ASosed::FindSosed();
	if (pSosed && FVector::Dist(pSosed->GetActorLocation(), GetCenter()) < Radius)
	{
		// A wall between them keeps the neighbor safe.
		FHitResult hit;
		FCollisionQueryParams params;
		params.AddIgnoredActor(this);
		params.AddIgnoredActor(pSosed);
		const bool bHit = GetWorld()->LineTraceSingleByChannel(hit, GetCenter(), pSosed->GetActorLocation(), ECC_PhysicsBody, params);
		if ((!bHit || (hit.GetActor() && !UFlatStatics::CheckIsWall(hit.GetActor()))) && pSosed->GetBehavior())
		{
			pSosed->GetBehavior()->NotifyEffect(ESosedEffect::SF_Firework, this);
		}
	}
	UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Explode, FTransform(GetCenter()));
	PlaySound(ExplodeSound, true, !fireBySosed);
	FlatComponent->SetMode(EFlatMode::FM_Delete);
	timer = -1.0f;
	if (pSparksComponent)
	{
		pSparksComponent->DestroyComponent();
		pSparksComponent = nullptr;
	}
	AudioComponent->Stop();
}

void AFirework::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	if (timer < 0.0f && FlatComponent->Mode == EFlatMode::FM_Free)
	{
		timer = DelayTime;
		AudioComponent->SetSound(PrepareSound.Sound);
		pSparksComponent = UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Sparks, FTransform(GetCenter()), false);
		AudioComponent->Play();
		fireBySosed = pActionMaker && pActionMaker->IsA<ASosed>();
		PlaySound(PrepareSound, false, !fireBySosed);
	}
}
