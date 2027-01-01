// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Handset.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Phone.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AHandset::AHandset()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &AHandset::OnApply);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &AHandset::OnInteractBegin);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &AHandset::OnInteractEnd);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnChangeModeDelegate.AddUObject(this, &AHandset::OnChangeMode);
}

void AHandset::BeginPlay()
{
	Super::BeginPlay();
	state = ES_NONE;
	if (Phone)
	{
		BaseMode();
	}
}

void AHandset::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_CALL_IN)
	{
		soundNotifyTimer -= DeltaTime;
		if (soundNotifyTimer <= 0.0f)
		{
			soundNotifyTimer = 0.5f;
			PlaySound(BellSound, false, true);
		}
	}
}

void AHandset::BaseMode()
{
	if (Phone)
	{
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		SetActorLocation(Phone->GetActorLocation() + Phone->GetActorRotation().RotateVector(Phone->HandsetDeltaLocation), false, nullptr, ETeleportType::TeleportPhysics);
		SetActorRotation(Phone->GetActorRotation() + Phone->HandsetDeltaRotation, ETeleportType::TeleportPhysics);
		InteractiveComponent->SetInteract(nullptr, false);
	}
}

bool AHandset::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (pApplyMaker && pApplyMaker->IsA<AHuman>())
	{
		APhone* pPhone = Cast<APhone>(pTarget);
		if (pPhone && pPhone == Phone)
		{
			BaseMode();
			return true;
		}
	}
	return false;
}

void AHandset::OnInteractBegin(AActor* pInteractMaker)
{
	AHandset* pOther = Phone && Phone->RelationPhone ? Phone->RelationPhone->Handset : nullptr;
	if (pOther && pOther->state == ES_NONE)
	{
		AudioComponent->SetSound(CallSound);
		state = ES_CALL_OUT;
		pOther->AudioComponent->SetSound(pOther->BellSound.Sound);
		pOther->AudioComponent->Play();
		pOther->state = ES_CALL_IN;
		pOther->soundNotifyTimer = RandFloat(0.5f);
	}
	else
	{
		AudioComponent->SetSound(BusySound);
		state = ES_ERROR;
	}
	AudioComponent->Play();
}

void AHandset::OnInteractEnd(AActor* pInteractMaker)
{
	AHandset* pOther = Phone && Phone->RelationPhone ? Phone->RelationPhone->Handset : nullptr;
	if (state == ES_CALL_OUT && pOther)
	{
		AudioComponent->Stop();
		pOther->AudioComponent->Stop();
		pOther->state = ES_NONE;
		state = ES_NONE;
	}
	if (state == ES_ERROR)
	{
		AudioComponent->Stop();
		state = ES_NONE;
	}
	if (state == ES_SAY && pOther)
	{
		state = ES_NONE;
		pOther->InteractiveComponent->bInteract = false;
		pOther->state = ES_NONE;
	}
}

void AHandset::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if ((newMode == EFlatMode::FM_HumanHand || newMode == EFlatMode::FM_SosedHand) && state == ES_CALL_IN)
	{
		state = ES_SAY;
		AudioComponent->Stop();
		AHandset* pOther = Phone->RelationPhone->Handset;
		pOther->AudioComponent->Stop();
		pOther->state = ES_SAY;
		InteractiveComponent->bInteract = true;
	}
}

#if WITH_EDITOR
void AHandset::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("Phone") && Phone && Phone->Handset == this)
	{
		Phone->Handset = nullptr;
	}
	Super::PreEditChange(e);
}

void AHandset::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("Phone"))
	{
		if (Phone)
		{
			Phone->Handset = this;
		}
		BaseMode();
	}
	Super::PostEditChangeProperty(e);
}
#endif
