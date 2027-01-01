#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Rifle.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/PuzzleSchool/RifleStand.h"

ARifle::ARifle()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ARifle::OnApply);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ARifle::OnAction);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ARifle::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ARifle::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnModeChanged.AddUObject(this, &ARifle::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
	ShotDelay = 1.0f;
}

void ARifle::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_nState = 0;
	m_pStand = NULL;
	m_fShotTime = ShotDelay;
}

void ARifle::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	m_fShotTime += DeltaSeconds;
	if (m_nState != 1)
	{
		return;
	}
	// aims where the player looks, the pitch within 30 degrees
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw = m_pHuman->GetControlRotation().Yaw;
	Rotation.Pitch = m_pHuman->GetControlRotation().Pitch;
	if (Rotation.Pitch >= 180.0f)
	{
		if (Rotation.Pitch < 330.0f)
		{
			Rotation.Pitch = 330.0f;
		}
	}
	else if (Rotation.Pitch > 30.0f)
	{
		Rotation.Pitch = 30.0f;
	}
	SetActorRotation(Rotation);
	// shoots on the left mouse button, lets the player go on E
	if (Cast<APlayerController>(m_pHuman->Controller)->IsInputKeyDown(EKeys::LeftMouseButton))
	{
		if (!m_bFire)
		{
			OnInteractChanged(m_pHuman);
			m_bFire = true;
		}
	}
	else
	{
		m_bFire = false;
	}
	if (Cast<APlayerController>(m_pHuman->Controller)->IsInputKeyDown(EKeys::E))
	{
		if (!m_bExit)
		{
			m_pHuman->Unhide();
			m_pHuman->SetActorLocation(m_vHumanLocation);
			m_nState = 0;
		}
	}
	else
	{
		m_bExit = false;
	}
}

bool ARifle::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (!pActor->GetClass()->IsChildOf<AHuman>())
	{
		return false;
	}
	ARifleStand* pStand = Cast<ARifleStand>(pTarget);
	if (!pStand)
	{
		return false;
	}
	SetActorLocation(pStand->GetActorLocation() + pStand->GetActorRotation().RotateVector(pStand->RiffleDelta.Location));
	SetActorRotation(pStand->GetActorRotation() + pStand->RiffleDelta.Rotation);
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	pStand->GetElectricComponent()->m_bEnabled = true;
	m_pStand = pStand;
	return true;
}

void ARifle::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pHuman && m_pStand)
	{
		m_vHumanLocation = pHuman->GetActorLocation();
		pHuman->SetActorLocation(StaticMeshComponent->Bounds.GetBox().GetCenter() + HumanDelta);
		pHuman->GetCharacterMovement()->Deactivate();
		m_pHuman = pHuman;
		m_nState = 1;
		m_bFire = false;
		m_bExit = true;
	}
}

void ARifle::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (OldMode == EFlatMode::FM_Fixed && NewMode != EFlatMode::FM_Fixed && m_pStand)
	{
		m_nState = 0;
		m_pStand->GetElectricComponent()->m_bEnabled = false;
		m_pStand = NULL;
	}
}

void ARifle::OnInteractChanged(AActor* pActor)
{
	ACharacter* pCharacter = Cast<ACharacter>(pActor);
	if (pCharacter && ShotDelay <= m_fShotTime)
	{
		m_fShotTime = 0.0f;
		// no more than 5 bullets: the free ones go
		if (m_Bullets.Num() > 5)
		{
			for (int32 i = 0; i < m_Bullets.Num(); i++)
			{
				if (m_Bullets[i]->FlatComponent->Mode == EFlatMode::FM_Free)
				{
					m_Bullets[i]->Destroy();
					m_Bullets.RemoveAt(i);
					i--;
					if (m_Bullets.Num() < 6)
					{
						break;
					}
				}
			}
		}
		// from the muzzle at 1500 to what the player aims at within 2000 (or where the player looks)
		FVector vEyes;
		FRotator rEyes;
		pCharacter->GetActorEyesViewPoint(vEyes, rEyes);
		FVector vLocation = GetActorLocation() + GetActorRotation().RotateVector(BulletDelta);
		FRotator rRotation = rEyes;
		ABullet* pBullet = Cast<ABullet>(GetWorld()->SpawnActor(BulletClass, &vLocation, &rRotation));
		m_Bullets.Add(pBullet);
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(pCharacter);
		Params.AddIgnoredActor(pBullet);
		if (GetWorld()->LineTraceSingleByChannel(Hit, vEyes, vEyes + rEyes.Vector() * 2000.0f, ECC_PhysicsBody, Params))
		{
			Cast<UPrimitiveComponent>(pBullet->GetRootComponent())->GetBodyInstance()->SetLinearVelocity((Hit.ImpactPoint - pBullet->GetActorLocation()).GetSafeNormal() * 1500.0f, false);
		}
		else
		{
			Cast<UPrimitiveComponent>(pBullet->GetRootComponent())->GetBodyInstance()->SetLinearVelocity(pCharacter->GetControlRotation().Vector() * 1500.0f, false);
		}
		PlaySound(ShotSound, true, true, GetCenter());
	}
}
