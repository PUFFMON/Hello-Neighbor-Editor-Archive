#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ASwitcher::ASwitcher()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	PartComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PartComponent"));
	PartComponent->SetCanEverAffectNavigation(false);
	PartComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	PartComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	PartComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	PartComponent->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ASwitcher::OnAction);
	HelperComponent->OnTransformSave.AddUObject(this, &ASwitcher::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ASwitcher::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ASwitcher::OnTransformCheck);
	FlatComponent->Type = EFlatType::FT_Static;
	FlatComponent->OnFlatHit.AddUObject(this, &ASwitcher::OnHit);
	Time = 0.5f;
}

void ASwitcher::BeginPlay()
{
	Super::BeginPlay();

	m_rStartRotation = PartComponent->GetRelativeTransform().Rotator();
	m_vStartLocation = PartComponent->GetRelativeTransform().GetLocation();
	if (!ElectricComponent->m_bEnabled)
	{
		OffLight();
	}
	else
	{
		OnLight();
	}
	for (int32 i = 0; i < 2; i++)
	{
		OnTransformSave(i);
	}
}

void ASwitcher::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_eState == SWS_TURNING_OFF)
	{
		m_fProgress -= DeltaSeconds / Time;
		if (m_fProgress > 0.0f)
		{
			PartComponent->SetRelativeRotation(FMath::Lerp(m_rStartRotation, m_rStartRotation + Delta.Rotation, m_fProgress));
			PartComponent->SetRelativeLocation(FMath::Lerp(m_vStartLocation, m_vStartLocation + Delta.Location, m_fProgress));
		}
		else
		{
			ChangeState(CS_CHANGE1);
			OffLight();
		}
	}
	else if (m_eState == SWS_TURNING_ON)
	{
		m_fProgress += DeltaSeconds / Time;
		if (m_fProgress < 1.0f)
		{
			PartComponent->SetRelativeRotation(FMath::Lerp(m_rStartRotation, m_rStartRotation + Delta.Rotation, m_fProgress));
			PartComponent->SetRelativeLocation(FMath::Lerp(m_vStartLocation, m_vStartLocation + Delta.Location, m_fProgress));
		}
		else
		{
			OnLight();
			ChangeState(CS_CHANGE1);
		}
	}
}

void ASwitcher::OnLight()
{
	m_eState = SWS_ON;
	m_fProgress = 1.0f;
	PartComponent->SetRelativeLocation(m_vStartLocation + Delta.Location);
	PartComponent->SetRelativeRotation(m_rStartRotation + Delta.Rotation);
	ElectricComponent->m_bEnabled = true;
}

void ASwitcher::OffLight()
{
	m_eState = SWS_OFF;
	m_fProgress = 0.0f;
	PartComponent->SetRelativeLocation(m_vStartLocation);
	PartComponent->SetRelativeRotation(m_rStartRotation);
	ElectricComponent->m_bEnabled = false;
}

void ASwitcher::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedOff[Index] == !ElectricComponent->m_bEnabled;
	}
}

void ASwitcher::OnTransformSave(int32 Index)
{
	m_bSavedOff[Index] = !ElectricComponent->m_bEnabled;
}

void ASwitcher::OnTransformSet(int32 Index, bool bInstant)
{
	if (bInstant)
	{
		if (m_bSavedOff[Index])
		{
			OffLight();
		}
		else
		{
			OnLight();
		}
	}
	else if (m_bSavedOff[Index])
	{
		SwitchOff();
	}
	else
	{
		SwitchOn();
	}
}

void ASwitcher::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (IsOnOrTurningOn())
	{
		PlaySound(OffSound, true, !(pActor && pActor->GetClass()->IsChildOf<ASosed>()), GetCenter());
		SwitchOff();
	}
	else
	{
		PlaySound(OnSound, true, !(pActor && pActor->GetClass()->IsChildOf<ASosed>()), GetCenter());
		SwitchOn();
	}
}

void ASwitcher::OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (pOtherActor && pOtherActor->GetClass()->IsChildOf<ABullet>())
	{
		ElectricComponent->m_bEnabled = !ElectricComponent->m_bEnabled;
	}
}

bool ASwitcher::IsOn()
{
	return m_eState == SWS_ON;
}

bool ASwitcher::IsOff()
{
	return m_eState == SWS_OFF;
}

bool ASwitcher::IsOffOrTurningOff()
{
	return m_eState == SWS_OFF || m_eState == SWS_TURNING_OFF;
}