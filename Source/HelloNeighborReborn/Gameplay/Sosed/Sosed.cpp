// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Framework/Util.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Sosed/ControlPoint.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Objects/Components/SpotComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/HumanHelpStruct.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Gameplay/Objects/NeighborAnimPoint.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehAnimPoint.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheck.h"
#include "Gameplay/Sosed/Behaviors/BehDemo.h"
#include "Gameplay/Sosed/Behaviors/Base/BehFall.h"
#include "Gameplay/Sosed/Behaviors/BehHouseWork.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehSetBucket.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehSetCamera.h"

#include "Landscape.h"

ASosed* ASosed::m_pThis = nullptr;
static bool GSkipTutorial = false;

namespace
{
	const FName SocketHead(TEXT("Skt_Head"));
	const float CatchDistance = 120.0f;
	const float MinDistanceTasks = 300.0f;

	/** Where a task is: its own point if it has one, else its object. */
	FVector GetScanPosition(const FScanResult& Scan)
	{
		if (Scan.m_pObject && Scan.m_vPos.IsZero())
		{
			return Scan.m_pObject->GetActorLocation();
		}
		return Scan.m_vPos;
	}
}

ASosed::ASosed()
{
	bDebugBehavior = false;
	bDebugLocation = false;
	bRenderScanner = false;
	bRenderPath = false;
	Head.GreenDistance = 6000.0f;
	Head.YellowDistance = 3000.0f;
	Head.RedDistance = 1000.0f;
	Head.AngleWidth = 120.0f;
	Head.AngleHeight = 90.0f;
	ScannerComponent = nullptr;
	m_fStealUp = 200.0f;
	m_fWalk = 550.0f;
	m_fRun = 900.0f;
	m_eIdleSpeed = ESpeedCharacter::STEALUP;
	m_eHuntSpeed = ESpeedCharacter::WALK;
	m_eAttackSpeed = ESpeedCharacter::RUN;
	m_fParamOnOffLight = 1.0f;
	m_fParamOnOffGenerator = 1.0f;
	m_fParamOpenCloseDoor = 0.3f;
	m_fParamOnOffTV = 1.0f;
	m_fParamOpenCloseTrap = 0.5f;
	m_fParamInOutStand = 0.3f;
	m_pGeneralGenerator = nullptr;
	m_fParamDelayThrowGlue = 5.0f;
	m_fParamMinDistanceThrowGlue = 300.0f;
	Home = nullptr;
	Flashlight = nullptr;
	m_nScanEveryFrame = 10;
	m_bVisibleHuman = false;
	m_bSleep = false;
	m_bGlue = false;
	m_bFall = false;
	m_eVisibleLevel = EVisibleLevel::VL_None;
	m_fTimerCheckVisibleHuman = 0.0f;
	m_eState = ENeighborState::NS_IDLE;
	m_fSuspicion = 0.0f;
	m_fTimeIgnoreMovingObject = 0.0f;
	m_pHeadSeeObject = nullptr;
	m_eSpeed = ESpeedCharacter::STEALUP;
	m_fTimerThrowGlue = 5.0f;
	m_nCounterFrame = 0;
	m_fTimerNoSeeHuman = 999.0f;
	PrimaryActorTick.bCanEverTick = true;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Sosed"));
	AIControllerClass = ASosedAIController::StaticClass();
	bDebugBehavior = true;
	bDebugLocation = true;
	ScannerComponent = CreateDefaultSubobject<UScannerComponent>(TEXT("ScannerComponent"));
	ScannerComponent->SetupAttachment(GetMesh(), TEXT("Skt_Head"));
	GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &ASosed::OnHit);
}

ASosed::~ASosed()
{
	// Only when it is really this one: the editor also cleans up old copies.
	if (m_pThis == this)
	{
		m_pThis = nullptr;
	}
}

void ASosed::Destroyed()
{
	Super::Destroyed();
	// Only when it is really this one: the editor also cleans up old copies.
	if (m_pThis == this)
	{
		m_pThis = nullptr;
	}
}

void ASosed::BeginPlay()
{
	if (!m_pThis)
	{
		m_pThis = this;
	}
	Super::BeginPlay();
	startLocation = GetActorLocation();
	m_pHuman = AHuman::FindHuman();
	lastStepTime = 0.0f;
	mointExists = false;
	if (m_nScanEveryFrame < 1)
	{
		m_nScanEveryFrame = 1;
	}
	Refresh();
	if (AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode()))
	{
		pGameMode->OnRefreshDelegate.AddUObject(this, &ASosed::Refresh);
	}
	if (ScannerComponent)
	{
		ScannerComponent->OnSeePawn.AddDynamic(this, &ASosed::OnSeePawn);
	}
	blindState = E_BLIND::EB_NONE;
}

void ASosed::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ASosed::ToStartLocation()
{
	SetActorLocation(startLocation, false, nullptr, ETeleportType::TeleportPhysics);
}

ANavigationData* ASosed::GetNavigationData()
{
	UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem();
	return NavSys ? NavSys->GetNavDataForProps(GetNavAgentPropertiesRef()) : nullptr;
}

void ASosed::PushBehavior(UBehavior* pBehavior)
{
	if (pBehavior)
	{
		m_Behaviors.Push(pBehavior);
	}
}

void ASosed::PopBehavior(bool bDestroy)
{
	if (m_Behaviors.Num() == 0)
	{
		return;
	}
	UBehavior* pBehavior = m_Behaviors.Pop();
	if (bDestroy)
	{
		pBehavior->DestroyBehavior();
	}
	pBehavior->Release();
}

void ASosed::DestroyBehaviorTo(UBehavior* pBehavior)
{
	for (int32 i = m_Behaviors.Num() - 1; i >= 0; --i)
	{
		if (m_Behaviors[i] == pBehavior)
		{
			break;
		}
		m_Behaviors[i]->Finish(EBehaviorExitCode::CODE_DESTROY);
	}
}

bool ASosed::InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pBehavior)
{
	check(pBehavior);
	if (!pBeforeBehavior)
	{
		m_Behaviors.Insert(pBehavior, 0);
		return true;
	}
	for (int32 i = m_Behaviors.Num() - 1; i >= 0; --i)
	{
		if (m_Behaviors[i] == pBeforeBehavior)
		{
			m_Behaviors.Insert(pBehavior, i + 1);
			return true;
		}
	}
	return false;
}

UBehavior* ASosed::GetBehavior()
{
	return m_Behaviors.Num() > 0 ? m_Behaviors.Top() : nullptr;
}

void ASosed::Refresh()
{
	SetState(ENeighborState::NS_IDLE);
	SetSleep(false);
	m_bVisibleHuman = false;
	m_bSleep = false;
	m_bGlue = false;
	m_bFall = false;
	m_eVisibleLevel = EVisibleLevel::VL_None;
	m_fTimerCheckVisibleHuman = 0.0f;
	m_fTimerNoSeeHuman = 999.0f;
	m_fSuspicion = 0.0f;
	m_pHeadSeeObject = nullptr;
	m_fTimerThrowGlue = m_fParamDelayThrowGlue;
	while (m_Behaviors.Num() != 0)
	{
		PopBehavior(true);
	}
	m_Behaviors.Reset();
	if (m_SpawnLocations.Num() != 0)
	{
		const FTransform& Transform = m_SpawnLocations[RandInt(m_SpawnLocations.Num())];
		SetActorLocation(Transform.GetLocation(), false, nullptr, ETeleportType::None);
		SetActorRotation(Transform.GetRotation());
	}
	else
	{
		SetActorLocation(startLocation, false, nullptr, ETeleportType::None);
	}
	ClearGroupTasks(EGroupTask::GROUP_BUG_ATTACK_SEARCH);
	ClearGroupTasks(EGroupTask::GROUP_FOOTPRINT);
	head.prevRotate = FRotator::ZeroRotator;
	head.curRotate = FRotator::ZeroRotator;
	head.humanVisible = EVisibleLevel::VL_None;
	head.eyesOpen = true;
	ResetAnims();
	seeHideLevel = EVisibleLevel::VL_None;
	DropObject(ESosedSocket::SS_Hand, nullptr);
	lastStepTime = 0.0f;
	blind = 0.0f;
	closeDoorsEnable = true;
	closeDoors.Empty();
	m_HuntControlPoints.Reset();
	for (TObjectIterator<AControlPoint> it; it; ++it)
	{
		AControlPoint* pActor = *it;
		if (pActor->IsActorInitialized())
		{
			m_HuntControlPoints.Add(pActor);
			pActor->SetState(EControlPointState::PS_POINT_NOT_VERIFIED);
		}
	}
	OnRefreshGameData();
}

void ASosed::ResetAnims()
{
	GetMesh()->SetAnimInstanceClass(Animations.BaseBlueprintClass);
	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	GetMesh()->InitializeAnimScriptInstance(true);
}

float ASosed::GetBlind()
{
	return blind;
}

void ASosed::SetBlind(float _blind)
{
	blind = _blind;
}

void ASosed::SetBlindState(E_BLIND eState)
{
	blindState = eState;
}

void ASosed::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	m_fTimeIgnoreMovingObject -= DeltaTime;

	while (m_Behaviors.Num() > 0 && m_Behaviors.Top()->IsReleased())
	{
		PopBehavior(false);
	}

	switch (m_eState)
	{
	case ENeighborState::NS_IDLE:
		if (m_Behaviors.Num() == 0)
		{
			CreateBehavior<UBehHouseWork>(nullptr);
		}
		else if (m_Behaviors[0]->GetClassType() != EBehaviorClassType::BEH_HOUSEWORK)
		{
			DestroyBehaviorTo(nullptr);
		}
		break;

	case ENeighborState::NS_HUNT:
		if (m_Behaviors.Num() == 0)
		{
			CreateBehavior<UBehHunt>(nullptr);
		}
		else if (m_Behaviors[0]->GetClassType() != EBehaviorClassType::BEH_HUNT)
		{
			DestroyBehaviorTo(nullptr);
		}
		break;

	case ENeighborState::NS_ATTACK:
		if (m_Behaviors.Num() == 0)
		{
			CreateBehavior<UBehAttack>(nullptr);
		}
		else if (m_Behaviors[0]->GetClassType() != EBehaviorClassType::BEH_ATTACK)
		{
			DestroyBehaviorTo(nullptr);
		}
		m_fTimerCheckVisibleHuman -= DeltaTime;
		m_fTimerThrowGlue -= DeltaTime;
		if (m_bVisibleHuman && m_fTimerCheckVisibleHuman < 0.0f)
		{
			m_bVisibleHuman = false;
			m_eVisibleLevel = EVisibleLevel::VL_None;
			m_vLastTransformHuman = m_pHuman->GetActorTransform();
			OnLoseHuman.Broadcast();
			m_pHeadSeeObject = nullptr;
		}
		switch (blindState)
		{
		case E_BLIND::EB_UPPING:
			blind = FMath::Min(blind + DeltaTime * 3.0f, 1.0f);
			if (blind >= 1.0f)
			{
				blindState = E_BLIND::EB_UPPED;
				blindTimer = 3.0f;
			}
			break;
		case E_BLIND::EB_UPPED:
			blindTimer -= DeltaTime;
			if (blindTimer <= 0.0f)
			{
				SetSpeed(m_eAttackSpeed);
				blindState = E_BLIND::EB_DOWNING;
			}
			break;
		case E_BLIND::EB_DOWNING:
			blind = FMath::Max(blind - DeltaTime * 3.0f, 0.0f);
			if (blind <= 0.0f)
			{
				blindState = E_BLIND::EB_NONE;
			}
			break;
		default:
			break;
		}
		break;

	case ENeighborState::NS_DEMO:
		if (m_Behaviors.Num() == 0)
		{
			CreateBehavior<UBehDemo>(nullptr)->Initialize(m_DemoTasks);
		}
		else if (m_Behaviors[0]->GetClassType() != EBehaviorClassType::BEH_DEMO)
		{
			DestroyBehaviorTo(nullptr);
		}
		break;

	}

	if (m_Behaviors.Num() > 0)
	{
		m_Behaviors.Top()->Tick(DeltaTime);
	}
	for (int32 i = m_Behaviors.Num() - 2; i >= 0; --i)
	{
		// A behavior may end others while it runs.
		UBehavior* pBeh = m_Behaviors.IsValidIndex(i) ? m_Behaviors[i] : nullptr;
		if (pBeh && pBeh->IsUpdateAlways())
		{
			pBeh->Tick(DeltaTime);
		}
	}

	m_LastListenSound.m_fTimerReset -= DeltaTime;
	if (m_LastListenSound.m_fTimerReset < 0.0f && m_LastListenSound.m_pSource)
	{
		m_LastListenSound = FListenSound();
	}

	if (m_pHuman && CheckHumanCatch())
	{
		m_pHuman->Die(GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.75f));
		SetState(ENeighborState::NS_ATTACK);
		RotationToPoint(m_pHuman->GetActorLocation());
	}
	if (m_pHeadSeeObject)
	{
		FVector vDirection = m_pHeadSeeObject->GetActorLocation() - GetActorLocation();
		vDirection.Normalize();
		Head.m_Rotator = vDirection.Rotation() - GetActorRotation();
	}
	lastStepTime += DeltaTime;
	m_fTimerNoSeeHuman += DeltaTime;

	// Things that were thrown at the neighbor.
	const FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(Flashlight);
	TArray<FOverlapResult> Overlaps;
	if (GetWorld()->OverlapMultiByChannel(Overlaps, GetActorLocation(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params))
	{
		for (int32 i = 0; i < Overlaps.Num(); ++i)
		{
			AFlatActor* pFlat = Overlaps[i].GetActor() ? Cast<AFlatActor>(Overlaps[i].GetActor()) : nullptr;
			if (!pFlat || pFlat->FlatComponent->Type != EFlatType::FT_Physic || pFlat->FlatComponent->Mode != EFlatMode::FM_Free
				|| pFlat->GetVelocity().Size() <= 100.0f || !pFlat->exData.m_pThrowCharacter)
			{
				continue;
			}
			const FVector vDirection = (GetActorLocation() - pFlat->GetCenter()).GetSafeNormal();
			if ((pFlat->GetVelocity().GetSafeNormal() | vDirection) <= 0.0f)
			{
				continue;
			}
			if (pFlat->exData.m_bPowerThrow)
			{
				pFlat->exData.m_bPowerThrow = false;
				Fall();
			}
			else
			{
				pFlat->GetPrimitiveComponent()->SetPhysicsLinearVelocity(-pFlat->GetVelocity() * 0.3f);
				GetBehavior()->NotifyCollide(pFlat);
			}
		}
	}

	// The head turned: look at every step in between.
	if (m_pHuman && head.prevRotate != head.curRotate)
	{
		float fMaxDelta = 0.0f;
		for (int32 i = 0; i < 3; ++i)
		{
			const float fFrom = i == 0 ? head.prevRotate.Pitch : (i == 1 ? head.prevRotate.Yaw : head.prevRotate.Roll);
			const float fTo = i == 0 ? head.curRotate.Pitch : (i == 1 ? head.curRotate.Yaw : head.curRotate.Roll);
			fMaxDelta = FMath::Max(FMath::Abs(DiffAnglesDeg(fFrom, fTo)), fMaxDelta);
		}
		head.humanVisible = EVisibleLevel::VL_None;
		const int32 nSteps = 1 - (int32)(fMaxDelta * -0.1f);
		for (int32 i = 0; i <= nSteps; ++i)
		{
			const EVisibleLevel eLevel = CalcHumanVisible(LerpRotators(head.prevRotate, head.curRotate, (float)i / (float)nSteps), false);
			if (eLevel > head.humanVisible)
			{
				head.humanVisible = eLevel;
			}
		}
		head.prevRotate = head.curRotate;
	}

	++m_nCounterFrame;
	if (m_nCounterFrame % m_nScanEveryFrame == 0)
	{
		m_nCounterFrame = 0;
		m_ModifiedObjects.Reset();
		if (!m_bSleep)
		{
			for (TObjectIterator<AFlatActor> it; it; ++it)
			{
				AFlatActor* pActor = *it;
				if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && ScannerComponent->IsVisibleActor(pActor))
				{
					FScanResult Scan;
					Scan.m_vVisiblePoint = pActor->GetActorLocation();
					if (pActor->IsScannerVisible(Scan, this))
					{
						m_fSuspicion += Scan.m_fValue;
						m_ModifiedObjects.Add(Scan);
						pActor->AddChange();
					}
				}
			}
			for (TObjectIterator<ALocationPoint> it; it; ++it)
			{
				ALocationPoint* pPoint = *it;
				if (!ScannerComponent->IsVisibleActor(pPoint))
				{
					continue;
				}
				FScanResult Scan;
				if (pPoint->IsScannerVisible(Scan, this) && (!pPoint->GetParentActor() || !IsIgnoreMovingObject() || !pPoint->GetParentActor()->IsFlying()))
				{
					m_fSuspicion += Scan.m_fValue;
					m_ModifiedObjects.Add(Scan);
				}
			}
		}
		if (m_eState == ENeighborState::NS_IDLE && m_fSuspicion >= 1.0f)
		{
			SetState(ENeighborState::NS_HUNT);
			::InsertBehavior<UBehHunt>(nullptr, nullptr);
		}
		if (m_ModifiedObjects.Num() != 0)
		{
			VisibleChangeObjects(m_ModifiedObjects);
		}
	}
}

void ASosed::Load(const FJsonObject* pJsonObject)
{
	const TSharedPtr<FJsonObject>* pJsonTasks = nullptr;
	if (!pJsonObject || !pJsonObject->TryGetObjectField(TEXT("Tasks"), pJsonTasks))
	{
		return;
	}
	for (int32 nGroup = 0; nGroup < (int32)EGroupTask::MAX_GROUP; ++nGroup)
	{
		const FString srGroup = TEXT("Group_") + FString::FromInt(nGroup);
		const TSharedPtr<FJsonObject>* pJsonGroup = nullptr;
		if (!(*pJsonTasks)->TryGetObjectField(srGroup, pJsonGroup))
		{
			continue;
		}
		for (int32 i = 0; i < 100; ++i)
		{
			UNeighborTask Obj;
			if (!JSON::GetJsonValue(pJsonGroup->Get(), TEXT("Task_") + FString::FromInt(i), Obj))
			{
				break;
			}
			m_DeferredTasks[nGroup].Add(new UNeighborTask(Obj));
		}
	}
}

void ASosed::LoadPost()
{
}

void ASosed::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	TSharedPtr<FJsonObject> pJsonTasks = MakeShareable(new FJsonObject());
	for (int32 nGroup = 0; nGroup < (int32)EGroupTask::MAX_GROUP; ++nGroup)
	{
		// What the neighbor heard and which tracks it saw is not kept.
		if (nGroup == (int32)EGroupTask::GROUP_SOUND_FLYOBJECT || nGroup == (int32)EGroupTask::GROUP_FOOTPRINT)
		{
			continue;
		}
		TSharedPtr<FJsonObject> pJsonGroup = MakeShareable(new FJsonObject());
		for (int32 i = 0; i < m_DeferredTasks[nGroup].Num(); ++i)
		{
			JSON::SetJsonValue(pJsonGroup.Get(), TEXT("Task_") + FString::FromInt(i), *m_DeferredTasks[nGroup][i]);
		}
		pJsonTasks->SetObjectField(TEXT("Group_") + FString::FromInt(nGroup), pJsonGroup);
	}
	pJsonObject->SetObjectField(TEXT("Tasks"), pJsonTasks);
}

void ASosed::AddSuspicion(float fValue)
{
	m_fSuspicion += fValue;
}

void ASosed::ListenSound(const FSound& Sound, const FVector& vLocation, AFlatActor* pSource)
{
	if (FVector::Dist(m_LastListenSound.m_vLocation, vLocation) < 100.0f)
	{
		return;
	}
	m_LastListenSound = FListenSound(pSource, vLocation, Sound, 3.0f);
	if (UBehavior* pBeh = GetBehavior())
	{
		pBeh->NotifyListen(Sound, vLocation, pSource);
	}
}

void ASosed::RotationToPoint(const FVector& vPoint)
{
	SetActorRotationYaw((vPoint - GetActorLocation()).GetSafeNormal2D().Rotation().Yaw);
}

void ASosed::SetActorRotationYaw(float Yaw)
{
	SetActorRotation(FRotator(0.0f, Yaw, 0.0f), ETeleportType::None);
}

void ASosed::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (UBehavior* pBeh = GetBehavior())
	{
		pBeh->NotifyAnim(pAnimNotify, pAnimation);
	}
}

void ASosed::SetSleep(bool bSleep)
{
	m_bSleep = bSleep;
	head.eyesOpen = !m_bSleep;
	const ECollisionResponse eResponse = m_bSleep ? ECR_Ignore : ECR_Block;
	UCapsuleComponent* pCapsule = GetCapsuleComponent();
	pCapsule->SetCollisionResponseToChannel(ECC_WorldDynamic, eResponse);
	pCapsule->SetCollisionResponseToChannel(ECC_Pawn, eResponse);
	pCapsule->SetCollisionResponseToChannel(ECC_PhysicsBody, eResponse);
	pCapsule->SetCollisionEnabled(m_bSleep ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
}

void ASosed::SetGlue(bool bGlue)
{
	m_bGlue = bGlue;
	SetSpeed(m_eSpeed);
}

void ASosed::SetFall(bool bFall)
{
	m_bFall = bFall;
}

bool ASosed::CanThrowGlue() const
{
	return m_fTimerThrowGlue < 0.0f && FVector::Dist(GetActorLocation(), m_pHuman->GetActorLocation()) > m_fParamMinDistanceThrowGlue;
}

void ASosed::ThrowGlue(AHuman* pHuman)
{
	OnThrowGlue(pHuman);
	m_fTimerThrowGlue = m_fParamDelayThrowGlue;
}

const UNeighborTask* ASosed::GetFreeTask()
{
	for (int32 nGroup = 0; nGroup < (int32)EGroupTask::MAX_GROUP; ++nGroup)
	{
		if (nGroup == (int32)EGroupTask::GROUP_GENERAL_SWITCH && m_pGeneralGenerator && !m_pGeneralGenerator->HasElectricity()
			&& !IsDublicateObject(m_pGeneralGenerator) && m_DeferredTasks[nGroup].Num() == 0)
		{
			FScanResult Scan;
			Scan.m_eType = FScanResult::GENERAL_SWITCH;
			Scan.m_fValue = 0.0f;
			Scan.m_pObject = m_pGeneralGenerator;
			UNeighborTask* Task = new UNeighborTask(Scan);
			Task->m_bResetPatrul = true;
			InsertTask(EGroupTask::GROUP_GENERAL_SWITCH, Task);
		}
		if (m_DeferredTasks[nGroup].Num() > 0)
		{
			return m_DeferredTasks[nGroup][0];
		}
	}
	return nullptr;
}

const UNeighborTask* ASosed::GeNearTask(UBehavior* pLaunchBehavior, float fMaxDistance)
{
	const FVector vSosedPos = GetActorLocation();
	const UNeighborTask* pNearTask = nullptr;
	float fMinDist = MAX_FLT;
	for (int32 nGroup = (int32)EGroupTask::GROUP_DOORS; nGroup < (int32)EGroupTask::MAX_GROUP; ++nGroup)
	{
		for (const UNeighborTask* Task : m_DeferredTasks[nGroup])
		{
			if (Task->m_ScanStruct.m_vPos.IsZero() && !Task->m_ScanStruct.m_pObject)
			{
				continue;
			}
			const float fDelta = FVector::Dist2D(GetScanPosition(Task->m_ScanStruct), vSosedPos);
			if (fDelta < fMinDist)
			{
				pNearTask = Task;
				fMinDist = fDelta;
			}
		}
	}
	if (!pNearTask || fMinDist > fMaxDistance)
	{
		return nullptr;
	}
	return CreateTask(pLaunchBehavior, pNearTask);
}

const UNeighborTask* ASosed::CreateTask(UBehavior* pLaunchBehavior, const UNeighborTask* pLaunchTask)
{
	if (!GetBehavior())
	{
		return nullptr;
	}
	const UNeighborTask* pTask = pLaunchTask ? pLaunchTask : GetFreeTask();
	if (!pTask)
	{
		return nullptr;
	}
	AFlatActor* pObject = pTask->m_ScanStruct.m_pObject;
	switch (pTask->m_eStatus)
	{
	case UNeighborTask::STATUS_CHECKOBJECT:
	{
		UBehCheck* pNew = ::InsertBehavior<UBehCheck>(pLaunchBehavior, pLaunchBehavior);
		if (!pObject)
		{
			pNew->FastInit(pTask->m_ScanStruct.m_vPos);
		}
		else if (pObject->IsA<AFlashlight>())
		{
			pNew->FastInit(pTask->m_ScanStruct.m_vVisiblePoint);
		}
		else if (ABulb* pBulb = Cast<ABulb>(pObject))
		{
			if (AFlatActor* pChangeActor = pBulb->FindChangeActor())
			{
				pNew->FastInit2(pChangeActor, nullptr);
			}
			else
			{
				// The lit floor under the lamp.
				const TArray<FVector>& Points = pBulb->GetBoundBoxLight();
				pNew->FastInit(FVector(Points[8].X, Points[8].Y, Points[7].Z));
			}
		}
		else if (AWindow* pWindow = Cast<AWindow>(pObject))
		{
			pNew->FastInit3(pWindow, pTask->m_ScanStruct.m_vPos);
		}
		else if (pObject->IsA<AVideoCamera>())
		{
			FVector vNavPos;
			if (ProjectPointToNavigation(pObject->GetActorLocation(), vNavPos))
			{
				pNew->FastInit2(pObject, &vNavPos);
			}
			else
			{
				pNew->FastInit2(pObject, nullptr);
			}
		}
		else if (pTask->m_ScanStruct.m_vPos.IsZero())
		{
			pNew->FastInit2(pObject, nullptr);
		}
		else
		{
			pNew->FastInit(pTask->m_ScanStruct.m_vPos);
		}
		break;
	}
	case UNeighborTask::STATUS_SETCAMERA:
		::InsertBehavior<UBehSetCamera>(pLaunchBehavior, pLaunchBehavior)->Initialize(pObject ? pObject->GetActorLocation() : pTask->m_ScanStruct.m_vPos);
		break;
	case UNeighborTask::STATUS_SETBUCKET:
		::InsertBehavior<UBehSetBucket>(pLaunchBehavior, pLaunchBehavior)->Initialize((ADoor*)pObject);
		break;
	}
	return pTask;
}

void ASosed::RemoveTask(const UNeighborTask* pTask)
{
	for (TArray<UNeighborTask*>& Tasks : m_DeferredTasks)
	{
		for (int32 i = 0; i < Tasks.Num(); ++i)
		{
			if (Tasks[i] == pTask)
			{
				Tasks.RemoveAt(i);
				return;
			}
		}
	}
}

void ASosed::ClearGroupTasks(EGroupTask eGroup)
{
	m_DeferredTasks[(int32)eGroup].Reset();
}

void ASosed::AddTask(EGroupTask eGroup, UNeighborTask* pTask)
{
	m_DeferredTasks[(int32)eGroup].Add(pTask);
}

void ASosed::InsertTask(EGroupTask eGroup, UNeighborTask* pTask)
{
	if (eGroup == EGroupTask::GROUP_SOUND_FLYOBJECT)
	{
		ClearGroupTasks(eGroup);
	}
	m_DeferredTasks[(int32)eGroup].Insert(pTask, 0);
}

bool ASosed::IsDublicateObject(const AFlatActor* pObject) const
{
	if (!pObject)
	{
		return false;
	}
	for (int32 nGroup = (int32)EGroupTask::GROUP_SOUND_FLYOBJECT; nGroup < (int32)EGroupTask::MAX_GROUP; ++nGroup)
	{
		for (const UNeighborTask* pTask : m_DeferredTasks[nGroup])
		{
			if (pTask->m_ScanStruct.m_pObject == pObject)
			{
				return true;
			}
		}
	}
	return false;
}

bool ASosed::IsAddObject(const FScanResult& Object)
{
	const bool bAlwaysAdd = Object.m_eType == FScanResult::CAMERA || Object.m_eType == FScanResult::TRAP || Object.m_eType == FScanResult::TUMBLER;
	for (const TArray<UNeighborTask*>& Tasks : m_DeferredTasks)
	{
		for (const UNeighborTask* Obj : Tasks)
		{
			if (FVector::Dist(GetScanPosition(Obj->m_ScanStruct), GetScanPosition(Object)) < MinDistanceTasks && !bAlwaysAdd)
			{
				return false;
			}
		}
	}
	return true;
}

void ASosed::VisibleChangeObjects(const TArray<FScanResult>& ModifiedObjects)
{
	bool bAlwaysRefresh = false;
	bool bNeedRefresh = false;
	TArray<FScanResult> Doors;
	for (const FScanResult& Object : ModifiedObjects)
	{
		switch (Object.m_eType)
		{
		case FScanResult::DOOR:
			Doors.Add(Object);
			if (m_DeferredTasks[(int32)EGroupTask::GROUP_DOORS].Num() == 0)
			{
				bNeedRefresh = true;
			}
			break;

		case FScanResult::CAMERA:
		case FScanResult::TRAP:
			InsertTask(EGroupTask::GROUP_REPAIRS, new UNeighborTask(Object));
			bNeedRefresh = true;
			break;

		case FScanResult::TUMBLER:
		{
			bNeedRefresh = true;
			ATumbler* pTumbler = Cast<ATumbler>(Object.m_pObject);
			AFlatActor* pChangeActor = pTumbler ? pTumbler->GetElectricityChangeObject() : nullptr;
			if (pChangeActor)
			{
				FScanResult Tmp = Object;
				Tmp.m_pObject = pChangeActor;
				Tmp.m_vPos = FVector::ZeroVector;
				if (!IsDublicateObject(pChangeActor))
				{
					InsertTask(EGroupTask::GROUP_REPAIRS, new UNeighborTask(Tmp));
				}
			}
			else
			{
				InsertTask(EGroupTask::GROUP_REPAIRS, new UNeighborTask(Object));
			}
			break;
		}

		case FScanResult::FOOTPRINT:
		{
			TArray<UNeighborTask*>& Tasks = m_DeferredTasks[(int32)EGroupTask::GROUP_FOOTPRINT];
			if (!IsDublicateObject(Object.m_pObject))
			{
				InsertTask(EGroupTask::GROUP_FOOTPRINT, new UNeighborTask(Object));
				bNeedRefresh = true;
			}
			else if (Tasks.Num() > 0)
			{
				// Follow the nearest print of the same flour.
				const float fLenNew = FVector::Dist(GetActorLocation(), Object.m_vPos);
				if (FVector::Dist(GetActorLocation(), Tasks[0]->m_ScanStruct.m_vPos) > fLenNew)
				{
					Tasks[0]->m_ScanStruct.m_vPos = Object.m_vPos;
				}
			}
			break;
		}

		case FScanResult::FLASHLIGHT:
		{
			const TArray<UNeighborTask*>& Tasks = m_DeferredTasks[(int32)EGroupTask::GROUP_SOUND_FLYOBJECT];
			if (Tasks.Num() > 0 && Tasks[0]->m_ScanStruct.m_pObject == Object.m_pObject
				&& FVector::Dist(Tasks[0]->m_ScanStruct.m_vVisiblePoint, Object.m_vVisiblePoint) < 100.0f)
			{
				break;
			}
			InsertTask(EGroupTask::GROUP_SOUND_FLYOBJECT, new UNeighborTask(Object));
			bAlwaysRefresh = true;
			break;
		}

		default:
			if (IsAddObject(Object))
			{
				AddTask(EGroupTask::GROUP_CHECK, new UNeighborTask(Object));
			}
			break;
		}
	}

	Doors.Sort([](const FScanResult& A, const FScanResult& B)
	{
		const ADoor* pDoorA = Cast<ADoor>(A.m_pObject);
		const ADoor* pDoorB = Cast<ADoor>(B.m_pObject);
		return (pDoorA ? pDoorA->GetCountPass() : 0) < (pDoorB ? pDoorB->GetCountPass() : 0);
	});
	for (const FScanResult& Object : Doors)
	{
		InsertTask(EGroupTask::GROUP_DOORS, new UNeighborTask(Object));
	}

	if (!bAlwaysRefresh)
	{
		bNeedRefresh = bNeedRefresh && m_DeferredTasks[(int32)EGroupTask::GROUP_SOUND_FLYOBJECT].Num() == 0;
	}
	if (UBehavior* pBeh = GetBehavior())
	{
		pBeh->NotifyAddNewTask(bAlwaysRefresh || bNeedRefresh);
	}
}

void ASosed::AddForTestInfo(const FScanResult& Object)
{
	m_ModifiedObjects.Push(Object);
	if (Object.m_pObject)
	{
		UE_LOG(LogTemp, Display, TEXT("Neighbor noticed: %s"), *Object.m_pObject->GetName());
	}
}

bool ASosed::ProjectPointToNavigation(const FVector& vPoint, FVector& vResult)
{
	FHitResult hit;
	if (GetWorld()->LineTraceSingleByChannel(hit, vPoint, FVector(vPoint.X, vPoint.Y, vPoint.Z - 10000.0f), ECollisionChannel::ECC_WorldStatic))
	{
		FNavLocation result;
		if (GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(hit.ImpactPoint, result, FVector::ZeroVector, GetNavigationData()))
		{
			vResult = result.Location;
			return true;
		}
	}
	return false;
}

void ASosed::SetTimeIgnoreMovingObject(float fTime)
{
	m_fTimeIgnoreMovingObject = fTime;
}

void ASosed::DestroyActor(const AFlatActor* pActor)
{
	int32 nCount = 0;
	for (TArray<UNeighborTask*>& Tasks : m_DeferredTasks)
	{
		for (int32 i = 0; i < Tasks.Num();)
		{
			if (Tasks[i]->m_ScanStruct.m_pObject && Tasks[i]->m_ScanStruct.m_pObject == pActor)
			{
				Tasks.RemoveAt(i);
				++nCount;
			}
			else
			{
				++i;
			}
		}
	}
	if (nCount > 0)
	{
		if (UBehavior* pBeh = GetBehavior())
		{
			pBeh->NotifyAddNewTask(true);
		}
	}
}

bool ASosed::IsMointhExists()
{
	return mointExists;
}

FVector ASosed::GetMoint()
{
	return moint;
}

void ASosed::SetMoint(bool exists, const FVector& _moint)
{
	mointExists = exists;
	moint = _moint;
}

FVector ASosed::GetHeadLocation()
{
	return GetMesh()->GetSocketLocation(SocketHead);
}

FRotator ASosed::GetHeadRotator() const
{
	return Head.m_Rotator;
}

void ASosed::SetHeadSeeObject(AActor* pActor)
{
	m_pHeadSeeObject = pActor;
}

FVector ASosed::GetSpeed()
{
	FVector velocity = FVector::ZeroVector;
	if (UBehavior* pBeh = GetBehavior())
	{
		velocity = pBeh->GetVelocity();
	}
	return velocity.IsZero() ? GetVelocity() : velocity;
}

void ASosed::SetEyesOpen(bool eyesOpen)
{
	head.eyesOpen = eyesOpen;
}

bool ASosed::IsEyesOpened()
{
	return head.eyesOpen;
}

void ASosed::OnAnimationStep()
{
	if (lastStepTime <= 0.1f)
	{
		return;
	}
	lastStepTime = 0.0f;
	const FVector vPos = GetActorLocation();
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	const FVector vEnd = vPos + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.1f);
	if (GetWorld()->LineTraceSingleByChannel(hit, vPos, vEnd, ECollisionChannel::ECC_WorldStatic, params) && hit.GetActor() && !hit.GetActor()->IsA<ALandscape>())
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sounds.StepSound, vPos);
	}
}

void ASosed::PlaySound(USoundCue* pSound)
{
	if (pSound)
	{
		AudioComponent->SetSound(pSound);
		AudioComponent->Play();
	}
}

void ASosed::StopSound(USoundCue* pSound)
{
	if (AudioComponent->Sound == pSound)
	{
		AudioComponent->Stop();
	}
}

void ASosed::SetState(ENeighborState State)
{
	m_eState = State;
	OnChangeState(State);
	if (m_eState == ENeighborState::NS_IDLE)
	{
		for (TObjectIterator<AFlatActor> it; it; ++it)
		{
			AFlatActor* pActor = *it;
			if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay())
			{
				pActor->ClearState();
				pActor->ResetPositionLocationPoint();
			}
		}
		m_fSuspicion = 0.0f;
	}
}





bool ASosed::IsTraceCapsuleToHuman()
{
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	params.AddIgnoredActor(m_pHuman);
	params.AddIgnoredActor(Flashlight);
	if (AFlatActor* pIntItem = m_pHuman->GetInventory()->GetCurrentObject())
	{
		params.AddIgnoredActor(pIntItem);
	}
	if (GetFromSocket(ESosedSocket::SS_Hand))
	{
		params.AddIgnoredActor(GetFromSocket(ESosedSocket::SS_Hand));
	}
	if (GetFromSocket(ESosedSocket::SS_Belt))
	{
		params.AddIgnoredActor(GetFromSocket(ESosedSocket::SS_Belt));
	}
	const FCollisionShape shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.8f);
	const float fUp = GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.2f;
	FHitResult hit;
	if (!GetWorld()->SweepSingleByChannel(hit, GetActorLocation() + FVector(0.0f, 0.0f, fUp), m_pHuman->GetActorLocation() + FVector(0.0f, 0.0f, fUp), FRotator::ZeroRotator.Quaternion(), ECollisionChannel::ECC_PhysicsBody, shape, params)
		&& !ALogicVolume::Check(EVolumeType::VT_NoVisible, m_pHuman))
	{
		FNavLocation result;
		UNavigationSystem* NavSys = GetWorld()->GetNavigationSystem();
		return NavSys->ProjectPointToNavigation(m_pHuman->GetActorLocation(), result, FVector::ZeroVector, NavSys->GetMainNavData(FNavigationSystem::DontCreate));
	}
	return false;
}

void ASosed::StopMove()
{
	if (Controller)
	{
		Controller->StopMovement();
	}
}

void ASosed::SetSpeed(ESpeedCharacter eSpeed)
{
	m_eSpeed = eSpeed;
	switch (eSpeed)
	{
	case ESpeedCharacter::STEALUP:
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fStealUp * 0.33333334f : m_fStealUp;
		break;
	case ESpeedCharacter::WALK:
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fWalk * 0.33333334f : m_fWalk;
		break;
	case ESpeedCharacter::RUN:
		GetCharacterMovement()->MaxWalkSpeed = m_bGlue ? m_fRun * 0.33333334f : m_fRun;
		break;
	}
}

void ASosed::Fall()
{
	::InsertBehavior<UBehFall>(m_Behaviors[0], nullptr)->Initialize(Animations.Fall);
	m_bFall = true;
}

bool ASosed::IsVisibleActor(const AActor* pActor) const
{
	return ScannerComponent->IsVisibleActor(pActor);
}

ASosed* ASosed::FindSosed()
{
	if (!m_pThis)
	{
		for (TObjectIterator<ASosed> it; it; ++it)
		{
			if (it->IsActorInitialized() && !it->GetName().Contains("_C"))
			{
				m_pThis = *it;
			}
		}
	}
	return m_pThis;
}

void ASosed::NotifyHumanHide(AFlatActor* pObject)
{
	if (UBehavior* pBeh = GetBehavior())
	{
		pBeh->NotifyHide(pObject);
	}
}

void ASosed::ResetHideSee()
{
	seeHideLevel = EVisibleLevel::VL_None;
}

bool ASosed::TakeObject(ESosedSocket socket, AFlatActor* pObject)
{
	if (sockets.Contains(socket))
	{
		DropObject(socket, nullptr);
	}
	if (pObject)
	{
		sockets.Add(socket, pObject);
		FName SocketName;
		if (socket == ESosedSocket::SS_Hand)
		{
			pObject->FlatComponent->SetMode(EFlatMode::FM_SosedHand);
			SocketName = *pObject->FlatComponent->Handle.SosedSocket;
		}
		else
		{
			pObject->FlatComponent->SetMode(EFlatMode::FM_SosedBelt);
			SocketName = TEXT("belt");
		}
		pObject->GetRootComponent()->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, SocketName);
		pObject->SetIgnoreScanner(true);
	}
	return true;
}
bool ASosed::TakeObject(AFlatActor* pObject)
{
	return TakeObject(ESosedSocket::SS_Hand, pObject);
}

bool ASosed::DropObject(ESosedSocket socket, AFlatActor* pObject)
{
	if (!sockets.Contains(socket))
	{
		return false;
	}
	AFlatActor* pItem = *sockets.Find(socket);
	if (pObject && pObject != pItem)
	{
		return false;
	}
	pItem->DetachRootComponentFromParent(true);
	pItem->FlatComponent->SetMode(EFlatMode::FM_Free);
	sockets.Remove(socket);
	pItem->SetIgnoreScanner(false);
	pItem->ResetPositionLocationPoint();
	return true;
}
bool ASosed::DropObject(AFlatActor* pObject)
{
	if (pObject)
	{
		if (pObject == GetFromSocket(ESosedSocket::SS_Hand))
		{
			DropObject(ESosedSocket::SS_Hand, pObject);
		}
		if (pObject == GetFromSocket(ESosedSocket::SS_Belt))
		{
			DropObject(ESosedSocket::SS_Belt, pObject);
		}
	}
	return false;
}

AFlatActor* ASosed::GetFromSocket(ESosedSocket socket)
{
	if (sockets.Contains(socket))
	{
		return *sockets.Find(socket);
	}
	return nullptr;
}

bool ASosed::CheckHumanCatch()
{
	if (!m_bSleep && m_pHuman && !m_bFall)
	{
		if ((m_pHuman->GetActorLocation() - GetActorLocation()).Size2D() <= CatchDistance && m_eVisibleLevel >= EVisibleLevel::VL_Green && blind <= 0.0f)
		{
			if (FMath::Abs(m_pHuman->GetActorLocation().Z - GetActorLocation().Z) < (m_pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) * 1.3f)
			{
				return true;
			}
		}
	}
	return false;
}

void ASosed::CloseDoor(ADoor* pDoor)
{
	if (closeDoorsEnable)
	{
		FCloseDoorSlot Slot;
		Slot.pDoor = pDoor;
		Slot.entered = false;
		Slot.delta = FVector::Dist2D(GetActorLocation(), pDoor->GetActorLocation());
		Slot.enterTime = 0.0f;
		closeDoors.Add(Slot);
	}
}

void ASosed::OnSeePawn(APawn* pOtherPawn)
{
	if (m_pHuman->GetState() == EHumanState::ES_CUPBOARD || m_pHuman->GetState() == EHumanState::ES_UNDERBED || !head.eyesOpen || m_eState == ENeighborState::NS_DEMO || m_pHuman->IsInvisibilityForScanner())
	{
		return;
	}
	bool bHumanInSosedHome = false;
	if (Home)
	{
		bHumanInSosedHome = Home->OverlapComponent(m_pHuman->GetActorLocation(), m_pHuman->GetActorRotation().Quaternion(), m_pHuman->GetCapsuleComponent()->GetCollisionShape());
	}
	bool bHumanInSelfHome = false;
	if (m_pHuman->GetHomeBox())
	{
		bHumanInSelfHome = m_pHuman->GetHomeBox()->OverlapComponent(m_pHuman->GetActorLocation(), m_pHuman->GetActorRotation().Quaternion(), m_pHuman->GetCapsuleComponent()->GetCollisionShape());
	}
	if (AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode()))
	{
		// In the dark the neighbor only sees a lit player.
		if ((int32)pGameMode->GetDayMode() == 3 && !IsIlluminatedHuman())
		{
			return;
		}
		if ((int32)pGameMode->GetDayMode() == 2 && UFlatStatics::FindRoom(m_pHuman->GetCameraPosition()) && !IsIlluminatedHuman())
		{
			return;
		}
	}
	switch (m_eState)
	{
	case ENeighborState::NS_IDLE:
		if (bHumanInSelfHome || !bHumanInSosedHome)
		{
			return;
		}
		break;
	case ENeighborState::NS_HUNT:
		if (bHumanInSelfHome)
		{
			// The player got home: give up.
			SetState(ENeighborState::NS_IDLE);
			::InsertBehavior<UBehHouseWork>(nullptr, nullptr)->Tick(0.0f);
			CreateBehavior<UBehAnim>(nullptr)->FastInit(Animations.PlayerInHome, 1, true);
			return;
		}
		break;
	case ENeighborState::NS_ATTACK:
		if (bHumanInSelfHome)
		{
			SetState(ENeighborState::NS_IDLE);
			UBehHouseWork* pBeh = ::InsertBehavior<UBehHouseWork>(nullptr, nullptr);
			pBeh->Tick(0.0f);
			::InsertBehavior<UBehAnim>(pBeh, pBeh)->FastInit(Animations.PlayerInHome, 1, true);
			return;
		}
		break;
	default:
		break;
	}
	m_bVisibleHuman = true;
	m_fTimerCheckVisibleHuman = ScannerComponent->SensingInterval + 1.0f;
	m_vLastTransformHuman = m_pHuman->GetTransform();
	const float fLen = (GetActorLocation() - m_pHuman->GetCameraPosition()).Size();
	if (fLen < Head.RedDistance)
	{
		m_eVisibleLevel = EVisibleLevel::VL_Red;
	}
	else
	{
		m_eVisibleLevel = fLen < Head.YellowDistance ? EVisibleLevel::VL_Yellow : EVisibleLevel::VL_Green;
	}
	OnVisibleHuman.Broadcast(m_pHuman);
}
void ASosed::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor)
	{
		return;
	}
	if (AFlatActor* pObject = Cast<AFlatActor>(OtherActor))
	{
		pObject->SetTimeIgnoreNeighborn(5.0f);
	}
	else if (AHuman* pHuman = Cast<AHuman>(OtherActor))
	{
		// Bumping into the neighbor ends the invisibility.
		pHuman->m_InvisibilityParams.m_fTimerNotMove = 0.0f;
	}
	if (UBehavior* pBeh = GetBehavior())
	{
		pBeh->NotifyHitObject(OtherActor);
	}
}

bool ASosed::IsVisibleHuman() const
{
	return m_bVisibleHuman;
}

bool ASosed::IsSkipTutorial()
{
	return GSkipTutorial;
}

void ASosed::SkipTutorial(bool Skip)
{
	GSkipTutorial = Skip;
}

EVisibleLevel ASosed::GetHumanVisible()
{
	return head.humanVisible;
}

EVisibleLevel ASosed::CalcHumanTargetVisible()
{
	return CalcHumanVisible(FRotator::ZeroRotator, true);
}

EVisibleLevel ASosed::CalcHumanVisible(const FRotator& headRotation, bool targetView)
{
	if (head.eyesOpen)
	{
		if (m_pHuman->GetState() == EHumanState::ES_CUPBOARD || m_pHuman->GetState() == EHumanState::ES_UNDERBED)
		{
			return seeHideLevel;
		}
		TArray<AActor*> ignored;
		ignored.Add(this);
		float visibled;
		if (targetView)
		{
			visibled = m_pHuman->CalcVisibled(GetMesh()->GetBoneLocation(TEXT("FC_eye_R")), Head.GreenDistance, &ignored);
		}
		else
		{
			visibled = m_pHuman->CalcVisibled(GetMesh()->GetBoneLocation(TEXT("FC_eye_R")), headRotation.Vector(), Head.GreenDistance, Head.AngleWidth, Head.AngleHeight, &ignored);
		}
		if (visibled > 0.5f)
		{
			m_fTimerNoSeeHuman = 0.0f;
			const float distance = (GetActorLocation() - m_pHuman->GetActorLocation()).Size();
			if (distance < Head.RedDistance)
			{
				return EVisibleLevel::VL_Red;
			}
			if (distance < Head.YellowDistance)
			{
				return EVisibleLevel::VL_Yellow;
			}
			return EVisibleLevel::VL_Green;
		}
	}
	return EVisibleLevel::VL_None;
}




bool ASosed::IsIlluminatedHuman() const
{
	for (TObjectIterator<AFlatActor> it; it; ++it)
	{
		AFlatActor* pActor = *it;
		if (!pActor->IsActorInitialized() || !pActor->HasActorBegunPlay())
		{
			continue;
		}
		for (UActorComponent* pComponent : pActor->GetComponentsByClass(USpotComponent::StaticClass()))
		{
			USpotComponent* pSpot = Cast<USpotComponent>(pComponent);
			if (pSpot && pSpot->IsCharacterIlluminated(m_pHuman))
			{
				return true;
			}
		}
	}
	return false;
}



