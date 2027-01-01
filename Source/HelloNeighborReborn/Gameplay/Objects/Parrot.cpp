// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Parrot.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Room.h"

AParrot::AParrot()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Static;
}

void AParrot::BeginPlay()
{
	Super::BeginPlay();
	state = ES_NONE;
	pHuman = AHuman::FindHuman();
	checkTimer = RandFloat(0.3f);
	viewTimer = 0.0f;
	detect = false;
	SkeletalMeshComponent->PlayAnimation(Animations.Idle, false);
}

void AParrot::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!pHuman)
	{
		return;
	}
	const FVector headLocation = SkeletalMeshComponent->GetBoneLocation(TEXT("ORG-head"));
	checkTimer += DeltaTime;
	if (checkTimer >= 0.3f)
	{
		checkTimer = FMath::Fmod(checkTimer, 0.3f);
		detect = UFlatStatics::FindRoom(headLocation) == UFlatStatics::FindRoom(pHuman->GetActorLocation());
	}
	if (state == ES_NONE)
	{
		if (!SkeletalMeshComponent->IsPlaying())
		{
			if (RandInt(4) == 0)
			{
				PlayRandIdle();
			}
			else
			{
				SkeletalMeshComponent->PlayAnimation(Animations.Idle, false);
			}
		}
		if (detect)
		{
			SkeletalMeshComponent->Stop();
			state = ES_EYE_TO_EYE;
			viewTimer = 0.0f;
			shoutsCount = 0;
		}
		return;
	}

	if (!SkeletalMeshComponent->IsPlaying())
	{
		if (RandInt(5) == 0)
		{
			PlayRandIdle();
		}
		else
		{
			SkeletalMeshComponent->PlayAnimation(Animations.Seen, false);
		}
	}
	if (!pHuman->IsPointInScreen(headLocation, this))
	{
		// Shouts while the player looks away.
		viewTimer += DeltaTime;
		if (viewTimer >= 0.5f)
		{
			SkeletalMeshComponent->PlayAnimation(Animations.Croaks, false);
			const FSound& Shout = shoutsCount == 0 ? NotSeeSound : shoutsCount == 1 ? NotSeeSound2 : NotSeeSound3;
			if (shoutsCount <= 2)
			{
				AudioComponent->SetSound(Shout.Sound);
				AudioComponent->Play();
			}
			PlaySound(Shout, false, true, pHuman->GetActorLocation());
			viewTimer = -0.5f;
			++shoutsCount;
		}
	}
	else
	{
		if (viewTimer < 0.0f)
		{
			viewTimer = FMath::Min(viewTimer + DeltaTime, 0.0f);
		}
		if (shoutsCount > 0)
		{
			AudioComponent->Stop();
			SkeletalMeshComponent->Stop();
			shoutsCount = 0;
		}
	}
	// Turns around when the player gets behind it.
	FRotator Rotation = SkeletalMeshComponent->GetRelativeTransform().Rotator();
	const FVector View = (SkeletalMeshComponent->GetComponentRotation() + FRotator(0.0f, 90.0f, 0.0f)).Vector();
	const FVector ToHuman = (pHuman->GetActorLocation() - headLocation).GetSafeNormal2D();
	if (FMath::Abs(RadToDeg(FMath::Acos(View.GetSafeNormal2D() | ToHuman))) > 97.0f)
	{
		Rotation.Yaw += 180.0f;
		SkeletalMeshComponent->SetRelativeRotation(Rotation);
	}
	if (!detect)
	{
		state = ES_NONE;
		AudioComponent->Stop();
	}
}

void AParrot::PlayRandIdle()
{
	const int32 r = RandInt(3);
	SkeletalMeshComponent->PlayAnimation(r == 0 ? Animations.RandIdle1 : r == 1 ? Animations.RandIdle2 : Animations.RandIdle3, false);
}
