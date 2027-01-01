// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Rifle.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/PuzzleSchool/RifleStand.h"

ARifle::ARifle()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
	ShotDelay = 1.0f;

	ApplyComponent->OnApply.BindUObject(this, &ARifle::OnApply);
	ActionComponent->OnAction.BindUObject(this, &ARifle::OnAction);
	InteractiveComponent->OnInteractOn.BindUObject(this, &ARifle::Shoot);
	InteractiveComponent->OnInteractOff.BindUObject(this, &ARifle::Shoot);
	FlatComponent->OnModeChanged.AddUObject(this, &ARifle::OnModeChanged);
}

void ARifle::BeginPlay()
{
	Super::BeginPlay();
	bUsed = 0;
	Stand = nullptr;
	ShotTime = ShotDelay;
}

void ARifle::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ShotTime += DeltaSeconds;
	if (!bUsed || !Human)
	{
		return;
	}

	// Follows the view of the player, but not further than 30 degrees up and down
	const FRotator View = Human->GetControlRotation();
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw = View.Yaw;
	Rotation.Pitch = View.Pitch < 180.0f ? FMath::Min(View.Pitch, 30.0f) : FMath::Max(View.Pitch, 330.0f);
	SetActorRotation(Rotation);

	APlayerController* PlayerController = Cast<APlayerController>(Human->GetController());
	if (!PlayerController)
	{
		return;
	}

	if (!PlayerController->IsInputKeyDown(EKeys::LeftMouseButton))
	{
		bShotKey = false;
	}
	else if (!bShotKey)
	{
		Shoot(Human);
		bShotKey = true;
	}

	if (!PlayerController->IsInputKeyDown(EKeys::E))
	{
		bLeaveKey = false;
	}
	else if (!bLeaveKey)
	{
		Human->LeaveMode();
		Human->SetActorLocation(OldLocation);
		bUsed = 0;
	}
}

bool ARifle::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ARifleStand* NewStand = Cast<ARifleStand>(HitActor);
	if (!Cast<AHuman>(User) || !NewStand)
	{
		return false;
	}

	SetActorLocation(NewStand->GetActorLocation() + NewStand->GetActorRotation().RotateVector(NewStand->RiffleDelta.Location));
	SetActorRotation(NewStand->GetActorRotation() + NewStand->RiffleDelta.Rotation);
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	NewStand->ElectricComponent->bLocalElectricity = true;
	NewStand->ElectricComponent->Update();
	Stand = NewStand;
	return true;
}

void ARifle::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	AHuman* NewHuman = Cast<AHuman>(User);
	if (!NewHuman || !Stand)
	{
		return;
	}

	OldLocation = NewHuman->GetActorLocation();
	NewHuman->SetActorLocation(StaticMeshComponent->Bounds.Origin + HumanDelta);
	NewHuman->GetCharacterMovement()->Deactivate();
	Human = NewHuman;
	bUsed = 1;
	bShotKey = false;

	// The key that started it is still down
	bLeaveKey = true;
}

void ARifle::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	if (OldMode == EFlatMode::FM_Fixed && NewMode != OldMode && Stand)
	{
		bUsed = 0;
		Stand->ElectricComponent->bLocalElectricity = false;
		Stand->ElectricComponent->Update();
		Stand = nullptr;
	}
}

void ARifle::Shoot(AActor* User)
{
	ACharacter* Shooter = Cast<ACharacter>(User);
	if (!Shooter || ShotDelay > ShotTime)
	{
		return;
	}
	ShotTime = 0.0f;

	for (int32 Index = 0; Index < Bullets.Num() && Bullets.Num() > 5;)
	{
		ABullet* OldBullet = Bullets[Index];
		if (!OldBullet || OldBullet->IsPendingKill())
		{
			Bullets.RemoveAt(Index);
		}
		else if (OldBullet->FlatComponent->Mode == EFlatMode::FM_Free)
		{
			OldBullet->Remove();
			Bullets.RemoveAt(Index);
		}
		else
		{
			++Index;
		}
	}

	FVector Eyes;
	FRotator View;
	Shooter->GetActorEyesViewPoint(Eyes, View);
	ABullet* Bullet = GetWorld()->SpawnActor<ABullet>(BulletClass, GetActorLocation() + GetActorRotation().RotateVector(BulletDelta), View);
	if (!Bullet)
	{
		return;
	}
	Bullets.Add(Bullet);

	// Flies to the point in the middle of the view, not just straight ahead
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(Shooter);
	Params.AddIgnoredActor(Bullet);
	FHitResult Hit;
	FVector Direction = Shooter->GetControlRotation().Vector();
	if (GetWorld()->LineTraceSingleByChannel(Hit, Eyes, Eyes + View.Vector() * 2000.0f, ECC_PhysicsBody, Params))
	{
		Direction = (Hit.Location - Bullet->GetActorLocation()).GetSafeNormal();
	}
	if (UPrimitiveComponent* Root = Bullet->GetRootPrimitive())
	{
		Root->SetPhysicsLinearVelocity(Direction * 1500.0f);
	}
}
