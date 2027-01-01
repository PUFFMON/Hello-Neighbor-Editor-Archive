#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

ATrap::ATrap()
	: m_eState(TS_OPEN)
	, m_pGrabObject(NULL)
	, m_pGrabCharacter(NULL)
	, m_pOpener(NULL)
{
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetCanEverAffectNavigation(false);
	RootComponent = BaseMesh;
	LeftPart = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftPart"));
	LeftPart->AttachToComponent(BaseMesh, FAttachmentTransformRules::KeepRelativeTransform);
	RightPart = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightPart"));
	RightPart->AttachToComponent(BaseMesh, FAttachmentTransformRules::KeepRelativeTransform);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ATrap::OnAction);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ATrap::BeginPlay()
{
	Super::BeginPlay();
}

void ATrap::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

AFlatActor* ATrap::GetGrabObject() const
{
	return m_pGrabObject;
}

TEnumAsByte<ETrapState> ATrap::GetTrapState() const
{
	return m_eState;
}

bool ATrap::IsGrabActor(AActor* Actor) const
{
	if (m_eState == TS_CLOSE)
	{
		return false;
	}
	ASosed* pSosed = ASosed::FindSosed();
	if (Actor == pSosed && pSosed->GetBehavior() && pSosed->GetState() != ENeighborState::NS_ATTACK)
	{
		return false;
	}
	for (TMap<ESosedSocket, AFlatActor*>::TConstIterator It(pSosed->m_Objects); It; ++It)
	{
		if (It.Value() == Actor)
		{
			return false;
		}
	}
	return true;
}

void ATrap::SetGrabObject(AActor* Object)
{
	bool bNotify = true;
	if (!Object && m_pGrabCharacter && m_pGrabCharacter->IsA<ASosed>())
	{
		bNotify = false;
	}
	m_pGrabObject = Cast<AFlatActor>(Object);
	m_pGrabCharacter = Cast<ACharacter>(Object);
	if (m_pGrabObject)
	{
		AttacherComponent->AttachTo(m_pGrabObject);
	}
	else if (!Object)
	{
		AttacherComponent->AttachTo(NULL);
	}
	else
	{
		AHuman* pHuman = Cast<AHuman>(Object);
		ASosed* pSosed = Cast<ASosed>(Object);
		if (pHuman)
		{
			pHuman->MakeTrapped(this);
		}
		else if (pSosed)
		{
			if (pSosed->GetBehavior())
			{
				pSosed->GetBehavior()->InTrap(this);
			}
			bNotify = false;
		}
	}
	if (bNotify)
	{
		m_nChangeStates ^= 1;
	}
	PlaySound(Sound, true, bNotify, GetCenter());
}

void ATrap::SetTrapState(ETrapState NewState)
{
	m_eState = NewState;
}

bool ATrap::CheckEnable(ACharacter* pCharacter)
{
	if (m_eState == TS_CLOSE)
	{
		m_pOpener = pCharacter;
		m_eState = TS_OPENING;
		if (pCharacter == AHuman::FindHuman())
		{
			m_nChangeStates ^= 1;
		}
		return true;
	}
	return false;
}

void ATrap::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	ACharacter* pCharacter = Cast<ACharacter>(pActor);
	if (m_eState == TS_CLOSE)
	{
		m_pOpener = pCharacter;
		m_eState = TS_OPENING;
		if (pCharacter == AHuman::FindHuman())
		{
			m_nChangeStates ^= 1;
		}
		SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));
		SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 10.0f));
	}
}
