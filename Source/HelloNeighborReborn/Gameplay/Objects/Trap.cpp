// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Trap.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

ATrap::ATrap()
{
	m_eState = TS_OPEN;
	m_pGrabObject = nullptr;
	m_pGrabCharacter = nullptr;
	m_pChargeCharacter = nullptr;
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetCanEverAffectNavigation(false);
	RootComponent = BaseMesh;
	LeftPart = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftPart"));
	LeftPart->AttachToComponent(BaseMesh, FAttachmentTransformRules::KeepRelativeTransform);
	RightPart = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightPart"));
	RightPart->AttachToComponent(BaseMesh, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
}

AFlatActor* ATrap::GetGrabObject() const
{
	return m_pGrabObject;
}

ETrapState ATrap::GetTrapState() const
{
	return m_eState;
}

bool ATrap::IsGrabActor(AActor* Actor) const
{
	if (Actor == this || !IsPostBeginPlay() || m_eState == TS_CLOSE)
	{
		return false;
	}
	ASosed* pSosed = ASosed::FindSosed();
	if (Actor == pSosed && pSosed->GetState() != ENeighborState::NS_ATTACK)
	{
		return false;
	}
	if (Actor == (AActor*)pSosed->GetFlashlight())
	{
		return false;
	}
	for (const auto& Pair : pSosed->GetSockets())
	{
		if (Pair.Value == Actor)
		{
			return false;
		}
	}
	if (Actor->GetRootComponent() && Actor->GetRootComponent()->Mobility != EComponentMobility::Movable)
	{
		return false;
	}
	return !Actor->IsA<ADoor>();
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
		AttacherComponent->Detach();
	}
	else
	{
		AHuman* pHuman = AHuman::FindHuman();
		ASosed* pSosed = ASosed::FindSosed();
		if (Object == pHuman)
		{
			pHuman->Mantrap(this);
		}
		else if (Object == pSosed)
		{
			pSosed->GetBehavior()->InTrap(this);
			bNotify = false;
		}
	}
	if (bNotify)
	{
		ChangeState(CS_CHANGE1);
	}
	PlaySound(Sound, true, bNotify, GetCenter());
}

void ATrap::SetTrapState(ETrapState NewState)
{
	m_eState = NewState;
}

bool ATrap::Charge(ACharacter* pChargeCharacter)
{
	if (m_eState == TS_CLOSE)
	{
		m_pChargeCharacter = pChargeCharacter;
		m_eState = TS_OPENING;
		if (pChargeCharacter == AHuman::FindHuman())
		{
			ChangeState(CS_CHANGE1);
		}
		m_vChargePos = GetActorLocation();
		return true;
	}
	if (m_eState == TS_OPEN)
	{
		m_pChargeCharacter = pChargeCharacter;
		m_vChargePos = GetActorLocation();
	}
	return false;
}

void ATrap::ChargeNeighbor(ASosed* pNeighbor)
{
	m_pChargeCharacter = pNeighbor;
	m_vChargePos = GetActorLocation();
	if (m_eState == TS_CLOSE || m_eState == TS_GRAB)
	{
		m_eState = TS_OPENING;
	}
}

void ATrap::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Load(pJsonObject);
	int32 nState = 0;
	if (pJsonObject->TryGetNumberField(TEXT("TrapState"), nState) && nState != m_eState)
	{
		if (m_eState == TS_OPEN)
		{
			m_eState = TS_CLOSING;
		}
		else if (m_eState == TS_CLOSE)
		{
			m_eState = TS_OPENING;
		}
	}
	FString srName;
	if (pJsonObject->TryGetStringField(TEXT("GrabObject"), srName))
	{
		// lifts the caught thing, so it falls into the trap again
		AFlatActor* pActor = FindActorByName<AFlatActor>(srName);
		if (pActor)
		{
			pActor->SetActorLocation(pActor->GetActorLocation() + FVector(0.0f, 0.0f, 130.0f));
		}
	}
	bool bChargeSosed = false;
	pJsonObject->TryGetBoolField(TEXT("ChargeSosed"), bChargeSosed);
	JSON::GetJsonValue(pJsonObject, TEXT("ChargePos"), m_vChargePos);
	if (bChargeSosed)
	{
		m_pChargeCharacter = ASosed::FindSosed();
	}
}

void ATrap::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Save(pJsonObject);
	if (m_eState <= TS_CLOSE)
	{
		pJsonObject->SetNumberField(TEXT("TrapState"), (double)m_eState);
	}
	if (m_pGrabObject)
	{
		pJsonObject->SetStringField(TEXT("GrabObject"), m_pGrabObject->GetName());
	}
	pJsonObject->SetBoolField(TEXT("ChargeSosed"), Cast<ASosed>(m_pChargeCharacter) != nullptr);
	JSON::SetJsonValue(pJsonObject, TEXT("ChargePos"), m_vChargePos);
}

void ATrap::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	if (Charge(Cast<ACharacter>(pActionMaker)))
	{
		SetActorRotation(FRotator::ZeroRotator);
		SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 10.0f));
	}
}
