#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Firework.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

AFirework::AFirework()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AFirework::OnAction);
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

	m_pSparks = NULL;
	m_fTime = -1.0f;
}

void AFirework::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (m_fTime < 0.0f && FlatComponent->Mode == EFlatMode::FM_Free)
	{
		m_fTime = DelayTime;
		m_pSparks = UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Sparks, GetActorTransform(), false);
		AudioComponent->SetSound(PrepareSound.Sound);
		AudioComponent->Play();
		m_bBySosed = pActor && pActor->GetClass()->IsChildOf<ASosed>();
		PlaySound(PrepareSound, false, !m_bBySosed, GetCenter());
	}
}

bool AFirework::CheckHide(AActor* pActor)
{
	const FVector vSize = pActor->GetRootComponent()->Bounds.GetBox().GetSize();
	return vSize.Z > 150.0f && (vSize.X > 150.0f || vSize.Y > 150.0f);
}

void AFirework::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_fTime > 0.0f)
	{
		m_fTime -= DeltaSeconds;
		if (m_fTime <= 0.0f)
		{
			// the Neighbor within Radius sees it, unless something big is in between
			ASosed* pSosed = ASosed::FindSosed();
			if (pSosed && (pSosed->GetActorLocation() - GetCenter()).Size() < Radius)
			{
				FHitResult Hit;
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(pSosed);
				Params.AddIgnoredActor(this);
				if (!GetWorld()->LineTraceSingleByChannel(Hit, GetCenter(), pSosed->GetActorLocation(), ECC_PhysicsBody, Params) ||
					(Hit.GetActor() && !CheckHide(Hit.GetActor())))
				{
					pSosed->GetBehavior()->NotifyEffect(ESosedEffect::SF_Firework, this);
				}
			}
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Explode, GetActorTransform());
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			m_fTime = -1.0f;
			m_pSparks->DestroyComponent();
			m_pSparks = NULL;
			AudioComponent->Stop();
			PlaySound(ExplodeSound, true, !m_bBySosed, GetCenter());
		}
	}
}
