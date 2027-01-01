#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/Sosed/Behaviors/BehStun.h"
#include "Net/UnrealNetwork.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "Kismet/GameplayStatics.h"
#include "Landscape.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/LocationPoint.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Door.h"
#include "EngineUtils.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilterDynamic.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilterStatic.h"
#include "Gameplay/Sosed/Navigation/NavArea_Door.h"
#include "Gameplay/Sosed/Behaviors/BehCheck.h"
#include "Gameplay/Sosed/Behaviors/BehDemo.h"
#include "Gameplay/Sosed/Behaviors/BehHouseWork.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehSetCamera.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"

TWeakObjectPtr<ASosed> ASosed::m_pThis;
bool ASosed::m_bSkipTutorial = true;

ASosed::ASosed()
	: ScannerComponent(NULL)
	, m_fStealUp(200.0f), m_fWalk(550.0f), m_fRun(900.0f)
	, m_eIdleSpeed(ESpeedCharacter::STEALUP), m_eHuntSpeed(ESpeedCharacter::WALK), m_eAttackSpeed(ESpeedCharacter::RUN)
	, m_fParamOnOffLight(1.0f), m_fParamOnOffGenerator(1.0f), m_fParamOpenCloseDoor(0.3f), m_fParamOnOffTV(1.0f)
	, m_fParamOpenCloseTrap(0.5f), m_fParamInOutStand(0.3f)
	, m_pGeneralGenerator(NULL), m_nHumanZone(0), m_fSeeTime(0.0f)
	, m_eState(ENeighborState::NS_IDLE), m_fAlarm(0.0f), m_fFlyingDelay(0.0f), m_pHeadSeeObject(NULL)
	, m_eSpeed(ESpeedCharacter::STEALUP)
{
	bDebugBehavior = false;
	bDebugLocation = false;
	bRenderScanner = false;
	bRenderPath = false;
	m_bVisibleHuman = false;
	m_bSleep = false;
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

void ASosed::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor)
	{
		AFlatActor* pFlat = Cast<AFlatActor>(OtherActor);
		if (pFlat)
		{
			pFlat->SetNoiseDelay(5.0f);
		}
		if (m_Behaviors.Num() > 0)
		{
			UBehavior* pBehavior = m_Behaviors[m_Behaviors.Num() - 1];
			if (pBehavior && !pBehavior->OnHit(OtherActor) && pBehavior->m_pParent)
			{
				pBehavior->m_pParent->NotifyHit(OtherActor);
			}
		}
	}
}

ASosed::~ASosed()
{
	if (m_pThis.Get() == this) m_pThis.Reset();
}

void ASosed::BeginPlay()
{
	m_pThis = this;
	Super::BeginPlay();
	for (TActorIterator<AActor> HangerIt(GetWorld()); HangerIt; ++HangerIt)
	{
		if (!HangerIt->GetClass()->GetName().Contains(TEXT("Hanger")) && !HangerIt->GetName().Contains(TEXT("Hanger"))) continue;
		TInlineComponentArray<UPrimitiveComponent*> Prims(*HangerIt);
		for (UPrimitiveComponent* Prim : Prims)
		{
			Prim->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
			Prim->SetCanEverAffectNavigation(false);
		}
	}
	m_vStartLocation = GetActorLocation();
	m_pHuman = AHuman::FindHuman();
	m_fStepTime = 0.0f;
	m_bLowMove = false;
	Rebuild();
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->OnRestoreLevel.AddUObject(this, &ASosed::Rebuild);
	}
	if (ScannerComponent)
	{
		ScannerComponent->OnSeePawn.AddDynamic(this, &ASosed::OnSeePawn);
	}
	m_nBlindState = 0;
}

void ASosed::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	while (m_Behaviors.Num()) PopBehavior(true);
	if (m_pThis.Get() == this) m_pThis.Reset();
	Super::EndPlay(EndPlayReason);
}

void ASosed::Destroyed()
{
	Super::Destroyed();
	if (m_pThis.Get() == this) m_pThis.Reset();
}

void ASosed::SetupPlayerInputComponent(class UInputComponent* InputComponent)
{
	Super::SetupPlayerInputComponent(InputComponent);
}

void ASosed::PopBehavior(bool bBreak)
{
	if (m_Behaviors.Num() != 0)
	{
		UBehavior* pBehavior = m_Behaviors.Pop();
		if (bBreak)
		{
			pBehavior->m_eExitCode = BREAK_CODE;
		}
		check(pBehavior->IsReleased());
		pBehavior->Release();
	}
}

void ASosed::PushBehavior(UBehavior* pBehavior)
{
	if (pBehavior)
	{
		m_Behaviors.Add(pBehavior);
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
	for (int32 i = m_Behaviors.Num() - 1; i >= 0; i--)
	{
		if (m_Behaviors[i] == pBeforeBehavior)
		{
			m_Behaviors.Insert(pBehavior, i + 1);
			return true;
		}
	}
	return false;
}

void ASosed::CutBehaviors(UBehavior* pBehavior)
{
	for (int32 i = m_Behaviors.Num() - 1; i >= 0; i--)
	{
		if (m_Behaviors[i] == pBehavior)
		{
			return;
		}
		m_Behaviors[i]->m_eExitCode = BREAK_CODE;
	}
}

UBehavior* ASosed::GetBehavior()
{
	if (m_Behaviors.Num() < 1)
	{
		return NULL;
	}
	return m_Behaviors[m_Behaviors.Num() - 1];
}

static bool IsLiveWorldS(UWorld* pWorld)
{
	if (!pWorld || !GEngine)
	{
		return false;
	}
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		if (Context.World() == pWorld)
		{
			return true;
		}
	}
	return false;
}

ASosed* ASosed::FindSosed()
{
	if (m_pThis.IsValid() && !IsLiveWorldS(m_pThis->GetWorld()))
	{
		m_pThis.Reset();
	}
	if (!m_pThis.IsValid())
	{
		for (TGameObjectIterator<ASosed> It; It; ++It)
		{
			if (IsLiveWorldS(It->GetWorld()) && It->GetWorld()->IsGameWorld() && It->IsActorInitialized())
			{
				m_pThis = *It;
			}
		}
	}
	return m_pThis.Get();
}

void ASosed::SkipTutorial(bool Skip)
{
	m_bSkipTutorial = Skip;
}

float ASosed::GetBlind()
{
	return m_fBlind;
}

FRotator ASosed::GetHeadRotator() const
{
	return Head.Rotator;
}

FVector ASosed::GetSpeed()
{
	if (m_Behaviors.Num() > 0)
	{
		const FVector vSpeed = m_Behaviors[m_Behaviors.Num() - 1]->OnGetSpeed();
		if (vSpeed != FVector::ZeroVector)
		{
			return vSpeed;
		}
	}
	return GetVelocity();
}

bool ASosed::IsVisibleHuman() const
{
	return m_bVisibleHuman;
}

bool ASosed::IsVisibleActor(AActor* pActor)
{
	return ScannerComponent->IsVisibleActor(pActor);
}

void ASosed::SetState(ENeighborState State)
{
	m_eState = State;
	OnChangeState(State);
	if (m_eState == ENeighborState::NS_IDLE)
	{
		for (TGameObjectIterator<AFlatActor> It; It; ++It)
		{
			if (It->IsActorInitialized() && It->HasActorBegunPlay())
			{
				It->ClearChangeStates();
				It->ResetLocationPoint();
			}
		}
		m_fAlarm = 0.0f;
	}
}

void ASosed::SetSleep(bool bSleep)
{
	m_bSleep = bSleep;
	m_bCanSee = !m_bSleep;
	if (!m_bSleep)
	{
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	else
	{
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Ignore);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void ASosed::SetSpeed(ESpeedCharacter eSpeed)
{
	m_eSpeed = eSpeed;
	if (eSpeed == ESpeedCharacter::STEALUP)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_fStealUp;
	}
	else if (eSpeed == ESpeedCharacter::WALK)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_fWalk;
	}
	else if (eSpeed == ESpeedCharacter::RUN)
	{
		GetCharacterMovement()->MaxWalkSpeed = m_fRun;
	}
}

FScanTask* ASosed::GetFirstScanTask()
{
	for (int32 i = 0; i < 7; i++)
	{
		if (m_ScanTasks[i].Num() != 0)
		{
			return &m_ScanTasks[i][0];
		}
	}
	return NULL;
}

void ASosed::AddScanTask(int32 nList, const FScanTask& Task)
{
	if (nList == 0)
	{
		m_ScanTasks[0].Reset();
	}
	m_ScanTasks[nList].Insert(Task, 0);
}

void ASosed::AddScanTaskBack(int32 nList, const FScanTask& Task)
{
	m_ScanTasks[nList].Add(Task);
}

bool ASosed::HasScanTask(AFlatActor* pObject)
{
	if (!pObject)
	{
		return true;
	}
	for (int32 i = 1; i < 7; i++)
	{
		for (int32 j = 0; j < m_ScanTasks[i].Num(); j++)
		{
			if (m_ScanTasks[i][j].m_pObject && m_ScanTasks[i][j].m_pObject == pObject)
			{
				return true;
			}
		}
	}
	return false;
}

void ASosed::RemoveScanTask(FScanTask* pTask)
{
	for (int32 i = 0; i < 7; i++)
	{
		for (int32 j = 0; j < m_ScanTasks[i].Num(); j++)
		{
			if (&m_ScanTasks[i][j] == pTask)
			{
				m_ScanTasks[i].RemoveAt(j);
				return;
			}
		}
	}
}

void ASosed::RemoveScanTasks(AFlatActor* pObject)
{
	int32 nRemoved = 0;
	for (int32 i = 0; i < 7; i++)
	{
		for (int32 j = 0; j < m_ScanTasks[i].Num(); )
		{
			if (m_ScanTasks[i][j].m_pObject && m_ScanTasks[i][j].m_pObject == pObject)
			{
				m_ScanTasks[i].RemoveAt(j);
				nRemoved++;
			}
			else
			{
				j++;
			}
		}
	}
	if (nRemoved > 0 && m_Behaviors.Num() > 0)
	{
		UBehavior* pBehavior = m_Behaviors[m_Behaviors.Num() - 1];
		if (pBehavior)
		{
			pBehavior->NotifyScanChanged(true);
		}
	}
}

FVector FScanResult::GetLocation() const
{
	if (m_pObject && m_vLocation.IsZero())
	{
		return m_pObject->GetActorLocation();
	}
	return m_vLocation;
}

bool ASosed::CheckScanResult(const FScanResult& Result)
{
	for (int32 i = 0; i < 7; i++)
	{
		for (int32 j = 0; j < m_ScanTasks[i].Num(); j++)
		{
			FScanTask& Task = m_ScanTasks[i][j];
			const FVector vDelta = Task.GetLocation() - Result.GetLocation();
			if (vDelta.Size() < 300.0f)
			{
				if (i == 5)
				{
					Task.m_vLocation = vDelta * 0.5f;
				}
				return false;
			}
		}
	}
	return true;
}

void ASosed::AddScanResults(const TArray<FScanResult>& Results)
{
	TArray<FScanResult> Doors;
	bool bNew = false;
	bool bNow = false;
	for (const FScanResult& Result : Results)
	{
		switch (Result.m_nType)
		{
		case 1:
			if (!IsValid(Cast<ADoor>(Result.m_pObject)) || !Cast<ADoor>(Result.m_pObject)->CanNeighborUse()) break;
			Doors.Add(Result);
			if (m_ScanTasks[3].Num() == 0)
			{
				bNew = true;
			}
			break;
		case 5:
		case 6:
			CheckScanResult(Result);
			m_ScanTasks[6].Insert(FScanTask(Result), 0);
			bNew = true;
			break;
		case 7:
		{
			bNew = true;
			ATumbler* pTumbler = Cast<ATumbler>(Result.m_pObject);
			if (!pTumbler || !pTumbler->m_pNotifier)
			{
				CheckScanResult(Result);
				m_ScanTasks[6].Insert(FScanTask(Result), 0);
				break;
			}
			FScanResult LightResult = Result;
			LightResult.m_vLocation = FVector::ZeroVector;
			LightResult.m_pObject = pTumbler->m_pNotifier;
			CheckScanResult(LightResult);
			if (!HasScanTask(pTumbler->m_pNotifier))
			{
				AddScanTask(6, FScanTask(LightResult));
			}
			break;
		}
		case 8:
			if (!HasScanTask(Result.m_pObject))
			{
				m_ScanTasks[3].Insert(FScanTask(Result), 0);
				bNew = true;
			}
			else if (m_ScanTasks[3].Num() != 0)
			{
				if (FVector::Dist(GetActorLocation(), Result.m_vLocation) < FVector::Dist(GetActorLocation(), m_ScanTasks[3][0].m_vLocation))
				{
					m_ScanTasks[3][0].m_vLocation = Result.m_vLocation;
				}
			}
			break;
		case 9:
			if (m_ScanTasks[0].Num() == 0 || m_ScanTasks[0][0].m_pObject != Result.m_pObject || FVector::Dist(m_ScanTasks[0][0].m_vObjectLocation, Result.m_vObjectLocation) >= 100.0f)
			{
				AddScanTask(0, FScanTask(Result));
				bNow = true;
			}
			break;
		default:
			if (CheckScanResult(Result))
			{
				m_ScanTasks[5].Add(FScanTask(Result));
			}
			break;
		}
	}
	Doors.Sort([](const FScanResult& A, const FScanResult& B) { return Cast<ADoor>(A.m_pObject)->GetCountPass() < Cast<ADoor>(B.m_pObject)->GetCountPass(); });
	for (const FScanResult& Door : Doors)
	{
		m_ScanTasks[4].Insert(FScanTask(Door), 0);
	}
	const bool bInterrupt = bNow || (bNew && m_ScanTasks[0].Num() == 0);
	if (m_Behaviors.Num() > 0)
	{
		UBehavior* pBehavior = m_Behaviors[m_Behaviors.Num() - 1];
		if (pBehavior)
		{
			pBehavior->NotifyScanChanged(bInterrupt);
		}
	}
}

FScanTask* ASosed::StartScanTask(UBehavior* pParent)
{
	if (m_Behaviors.Num() < 1 || !m_Behaviors[m_Behaviors.Num() - 1])
	{
		return NULL;
	}
	FScanTask* pTask;
	for (pTask = GetFirstScanTask(); ; pTask = GetFirstScanTask())
	{
		if (!pTask)
		{
			return NULL;
		}
		ADoor* TaskDoor = Cast<ADoor>(pTask->m_pObject);
		if (TaskDoor && !TaskDoor->CanNeighborUse()) { RemoveScanTask(pTask); continue; }
		if (pTask->m_nStage == 0)
		{
			break;
		}
		if (pTask->m_nStage == 1)
		{
			UBehSetCamera* pSetCamera = ::InsertBehavior<UBehSetCamera>(pParent, pParent);
			pSetCamera->m_vLocation = pTask->m_pObject ? pTask->m_pObject->GetActorLocation() : pTask->m_vLocation;
			return pTask;
		}
	}
	UBehCheck* pCheck = ::InsertBehavior<UBehCheck>(pParent, pParent);
	if (!pTask->m_pObject)
	{
		pCheck->m_vLocation = pTask->m_vLocation;
	}
	else if (pTask->m_pObject->IsA<AFlashlight>())
	{
		pCheck->m_vLocation = pTask->m_vObjectLocation;
	}
	else if (ABulb* pBulb = Cast<ABulb>(pTask->m_pObject))
	{
		AElectric* pChanged = pBulb->FindChanged();
		if (pChanged)
		{
			pCheck->FastCheck(pChanged, NULL);
		}
		else
		{
			pCheck->m_vLocation = FVector(pBulb->m_Points[8].X, pBulb->m_Points[8].Y, pBulb->m_Points[7].Z);
		}
	}
	else if (AWindow* pWindow = Cast<AWindow>(pTask->m_pObject))
	{
		pCheck->m_vLocation = pTask->m_vLocation;
		pCheck->m_pTarget = pWindow;
		pCheck->m_pWindow = pWindow;
	}
	else if (AVideoCamera* pCamera = Cast<AVideoCamera>(pTask->m_pObject))
	{
		FVector vLocation;
		if (ProjectPoint(pCamera->GetActorLocation(), vLocation))
		{
			pCheck->FastCheck(pCamera, &vLocation);
		}
		else
		{
			pCheck->FastCheck(pCamera, NULL);
		}
	}
	else if (pTask->m_vLocation.IsZero())
	{
		pCheck->FastCheck(pTask->m_pObject, NULL);
	}
	else
	{
		pCheck->m_vLocation = pTask->m_vLocation;
	}
	return pTask;
}

void ASosed::ResetAnimation()
{
	GetMesh()->SetAnimInstanceClass(Animations.BaseBlueprintClass);
	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	GetMesh()->InitializeAnimScriptInstance(true);
}

void ASosed::Rebuild()
{
	SetState(ENeighborState::NS_IDLE);
	SetSleep(false);
	m_bVisibleHuman = false;
	m_nHumanZone = 0;
	m_fSeeTime = 0.0f;
	m_fUnseenTime = 999.0f;
	m_fAlarm = 0.0f;
	m_pHeadSeeObject = NULL;
	while (m_Behaviors.Num() != 0)
	{
		PopBehavior(true);
	}
	m_Behaviors.Reset();
	SetActorLocation(m_vStartLocation);
	m_ScanTasks[1].Reset();
	m_ScanTasks[3].Reset();
	m_rHeadFrom = FRotator::ZeroRotator;
	m_rHeadTo = FRotator::ZeroRotator;
	m_nHeadZone = 0;
	m_bCanSee = true;
	ResetAnimation();
	m_nHideZone = 0;
	DoRelease(ESosedSocket::SS_Hand, NULL);
	m_fStepTime = 0.0f;
	m_fBlind = 0.0f;
	m_bCloseDoors = true;
	m_Doors.Empty();
	m_ControlPoints.Reset();
	for (TGameObjectIterator<AControlPoint> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			m_ControlPoints.Add(*It);
			It->m_eState = PS_POINT_NOT_VERIFIED;
		}
	}
}

void ASosed::OnSeePawn(APawn* pOtherPawn)
{
	if (!m_pHuman) return;
	if (m_pHuman->GetState() != 2 && m_pHuman->GetState() != 3 && m_bCanSee && m_eState != ENeighborState::NS_DEMO)
	{
		const bool bInSosedHome = m_pHuman->IsNeighborHome();
		const bool bInHumanHome = m_pHuman->IsHome();
		if (m_eState == ENeighborState::NS_IDLE)
		{
			if (bInHumanHome)
			{
				return;
			}
			if (!bInSosedHome)
			{
				return;
			}
		}
		else if ((m_eState == ENeighborState::NS_HUNT || m_eState == ENeighborState::NS_ATTACK) && bInHumanHome)
		{
			if (m_eState != ENeighborState::NS_IDLE)
			{
				SetState(ENeighborState::NS_IDLE);
			}
			return;
		}
		m_bVisibleHuman = true;
		m_fSeeTime = ScannerComponent->SensingInterval + 1.0f;
		m_HumanTransform = m_pHuman->GetTransform();
		const float fDistance = (GetActorLocation() - m_HumanTransform.GetLocation()).Size();
		if (fDistance < Head.RedDistance)
		{
			m_nHumanZone = 3;
		}
		else
		{
			m_nHumanZone = (fDistance < Head.YellowDistance) ? 2 : 1;
		}
		OnSeeHuman.Broadcast(m_pHuman);
	}
}

uint8 ASosed::CalcHumanZone(const FRotator& HeadRotation, bool bAround)
{
	if (m_bCanSee)
	{
		const int32 nHumanState = m_pHuman->GetState();
		if (nHumanState == 2 || nHumanState == 3)
		{
			return m_nHideZone;
		}
		TArray<AActor*> IgnoreActors;
		IgnoreActors.Add(this);
		float fVisibility;
		if (!bAround)
		{
			fVisibility = m_pHuman->CalcVisibility(GetMesh()->GetBoneLocation(TEXT("FC_eye_R")), HeadRotation.Vector(), Head.GreenDistance, Head.AngleWidth, Head.AngleHeight, IgnoreActors);
		}
		else
		{
			fVisibility = m_pHuman->CalcVisibility(GetMesh()->GetBoneLocation(TEXT("FC_eye_R")), Head.GreenDistance, IgnoreActors);
		}
		if (fVisibility > 0.5f)
		{
			m_fUnseenTime = 0.0f;
			const float fDistance = (GetActorLocation() - m_pHuman->GetActorLocation()).Size();
			if (fDistance < Head.RedDistance)
			{
				return 3;
			}
			if (fDistance >= Head.YellowDistance)
			{
				return 1;
			}
			return 2;
		}
	}
	return 0;
}

bool ASosed::CheckCatch()
{
	if (!m_bSleep)
	{
		if ((m_pHuman->GetActorLocation() - GetActorLocation()).Size2D() <= 120.0f && m_nHumanZone != 0 && m_fBlind <= 0.0f)
		{
			if (FMath::Abs(m_pHuman->GetActorLocation().Z - GetActorLocation().Z) < (m_pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) * 1.3f)
			{
				return true;
			}
		}
	}
	return false;
}

void ASosed::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_pHuman && m_pHuman->GetState() == 4)
	{
		while (m_Behaviors.Num()) PopBehavior(true);
		if (GetController()) GetController()->StopMovement();
		GetCharacterMovement()->StopMovementImmediately();
		ConsumeMovementInputVector();
		return;
	}

	m_fFlyingDelay -= DeltaSeconds;
	while (m_Behaviors.Num() != 0)
	{
		if (!m_Behaviors[m_Behaviors.Num() - 1]->IsReleased())
		{
			break;
		}
		PopBehavior(false);
	}

	switch (m_eState)
	{
	case ENeighborState::NS_IDLE:
		if (m_Behaviors.Num() > 0)
		{
			if (m_Behaviors[0]->GetClassType() != BEH_HOUSEWORK)
			{
				CutBehaviors(NULL);
			}
		}
		else
		{
			CreateBehavior<UBehHouseWork>(NULL);
		}
		break;
	case ENeighborState::NS_HUNT:
		if (m_Behaviors.Num() > 0)
		{
			if (m_Behaviors[0]->GetClassType() != BEH_HUNT)
			{
				CutBehaviors(NULL);
			}
		}
		else
		{
			CreateBehavior<UBehHunt>(NULL);
		}
		break;
	case ENeighborState::NS_ATTACK:
		if (m_Behaviors.Num() > 0)
		{
			if (m_Behaviors[0]->GetClassType() != BEH_ATTACK)
			{
				CutBehaviors(NULL);
			}
		}
		else
		{
			CreateBehavior<UBehAttack>(NULL);
		}
		m_fSeeTime -= DeltaSeconds;
		if (m_bVisibleHuman && m_fSeeTime < 0.0f)
		{
			m_nHumanZone = 0;
			m_bVisibleHuman = false;
			m_HumanTransform = m_pHuman->GetTransform();
			OnLostHuman.Broadcast();
		}
		if (m_nBlindState == 1)
		{
			m_fBlind = FMath::Min(m_fBlind + DeltaSeconds * 3.0f, 1.0f);
			if (m_fBlind >= 1.0f)
			{
				m_nBlindState = 2;
				m_fBlindTime = 3.0f;
			}
		}
		else if (m_nBlindState == 2)
		{
			m_fBlindTime -= DeltaSeconds;
			if (m_fBlindTime <= 0.0f)
			{
				SetSpeed(m_eAttackSpeed);
				m_nBlindState = 3;
			}
		}
		else if (m_nBlindState == 3)
		{
			m_fBlind = FMath::Max(m_fBlind - DeltaSeconds * 3.0f, 0.0f);
			if (m_fBlind <= 0.0f)
			{
				m_nBlindState = 0;
			}
		}
		break;
	case ENeighborState::NS_DEMO:
		if (m_Behaviors.Num() > 0)
		{
			if (m_Behaviors[0]->GetClassType() != BEH_DEMO)
			{
				CutBehaviors(NULL);
			}
		}
		else
		{
			CreateBehavior<UBehDemo>(NULL)->InitTasks(m_DemoTasks);
		}
		break;
	}

	if (m_Behaviors.Num() != 0)
	{
		m_Behaviors[m_Behaviors.Num() - 1]->Tick(DeltaSeconds);
	}
	for (int32 i = m_Behaviors.Num() - 2; i >= 0; i--)
	{
		if (m_Behaviors[i] && m_Behaviors[i]->m_bTickAlways)
		{
			m_Behaviors[i]->Tick(DeltaSeconds);
		}
	}

	m_HeardSound.Time -= DeltaSeconds;
	if (m_HeardSound.Time < 0.0f && m_HeardSound.pActor)
	{
		m_HeardSound = FHeardSound();
	}

	if (m_pHuman && CheckCatch())
	{
		if (GetController()) GetController()->StopMovement();
		GetCharacterMovement()->StopMovementImmediately();
		ConsumeMovementInputVector();
		m_pHuman->Die(GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.75f));
		SetState(ENeighborState::NS_ATTACK);
		RotateTo(m_pHuman->GetActorLocation());
	}

	if (m_pHeadSeeObject)
	{
		FVector vDirection = m_pHeadSeeObject->GetActorLocation() - GetActorLocation();
		vDirection.Normalize();
		Head.Rotator = vDirection.Rotation() - GetActorRotation();
	}

	m_fBulletStun -= DeltaSeconds;
	m_fStepTime += DeltaSeconds;
	m_fUnseenTime += DeltaSeconds;

	FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	TArray<FOverlapResult> Overlaps;
	if (GetWorld()->OverlapMultiByChannel(Overlaps, GetActorLocation(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params))
	{
		for (int32 i = 0; i < Overlaps.Num(); i++)
		{
			if (Overlaps[i].GetActor())
			{
				AFlatActor* pFlat = Cast<AFlatActor>(Overlaps[i].GetActor());
				if (pFlat && pFlat->GetFlatComponent()->Type == EFlatType::FT_Physic && pFlat->GetFlatComponent()->Mode == EFlatMode::FM_Free && pFlat->GetVelocity().Size() > 100.0f)
				{
					const FVector vDirection = (GetActorLocation() - pFlat->GetCenter()).GetSafeNormal();
					if ((pFlat->GetVelocity().GetSafeNormal() | vDirection) > 0.0f)
					{
						pFlat->GetPrimitiveComponent()->SetPhysicsLinearVelocity(-pFlat->GetVelocity() * 0.3f);
						UBehavior* pBehavior = GetBehavior();
						if (pFlat->IsA<ABullet>() && m_fBulletStun <= 0.0f)
						{
							m_fBulletStun = 6.0f;
							if (pBehavior) CreateBehavior<UBehStun>(pBehavior)->FastInit(4.0f);
						}
						if (pBehavior && !pBehavior->OnCrash(pFlat) && pBehavior->m_pParent)
						{
							pBehavior->m_pParent->NotifyCrash(pFlat);
						}
					}
				}
			}
		}
	}

	if (m_pHuman && m_rHeadFrom != m_rHeadTo)
	{
		float fMaxDelta = 0.0f;
		for (int32 i = 0; i < 3; i++)
		{
			float fFrom;
			float fTo;
			if (i == 0)
			{
				fFrom = m_rHeadFrom.Pitch;
				fTo = m_rHeadTo.Pitch;
			}
			else if (i == 1)
			{
				fFrom = m_rHeadFrom.Yaw;
				fTo = m_rHeadTo.Yaw;
			}
			else
			{
				fFrom = m_rHeadFrom.Roll;
				fTo = m_rHeadTo.Roll;
			}
			fMaxDelta = FMath::Max(FMath::Abs(UFlatStatics::DiffAngle(fFrom, fTo)), fMaxDelta);
		}
		m_nHeadZone = 0;
		const int32 nSteps = 1 - (int32)(fMaxDelta * -0.1f);
		for (int32 i = 0; i <= nSteps; i++)
		{
			const FRotator Rotation = FMath::Lerp(m_rHeadFrom, m_rHeadTo, (float)i / (float)nSteps);
			const uint8 nZone = CalcHumanZone(Rotation, false);
			if (nZone > m_nHeadZone)
			{
				m_nHeadZone = nZone;
			}
		}
		m_rHeadFrom = m_rHeadTo;
	}

	m_Noises.Reset();
	if (!m_bSleep)
	{
		for (TGameObjectIterator<AFlatActor> It; It; ++It)
		{
			if (It->IsActorInitialized() && It->HasActorBegunPlay())
			{
				if (ScannerComponent->IsVisibleActor(*It))
				{
					FScanResult Noise;
					Noise.m_vObjectLocation = It->GetActorLocation();
					if (It->ScanNoise(Noise, this))
					{
						m_fAlarm += Noise.m_fLoudness;
						m_Noises.Add(Noise);
						It->m_nHeardCount++;
					}
				}
			}
		}
		for (TGameObjectIterator<ALocationPoint> It; It; ++It)
		{
			if (ScannerComponent->IsVisibleActor(*It))
			{
				FScanResult Noise;
				if (It->ScanNoise(Noise, this) && (!It->m_pFlatActor || m_fFlyingDelay <= 0.0f || !It->m_pFlatActor->IsFlying()))
				{
					m_fAlarm += Noise.m_fLoudness;
					m_Noises.Add(Noise);
				}
			}
		}
	}

	if (m_eState == ENeighborState::NS_IDLE && m_fAlarm >= 1.0f)
	{
		SetState(ENeighborState::NS_HUNT);
		::InsertBehavior<UBehHunt>(NULL, NULL);
	}
	if (m_Noises.Num() != 0)
	{
		AddScanResults(m_Noises);
	}
}

bool ASosed::TakeObject(ESosedSocket Socket, AFlatActor* pObject)
{
	if (m_Objects.Contains(Socket))
	{
		DoRelease(Socket, NULL);
	}
	if (pObject)
	{
		m_Objects.Add(Socket, pObject);
		const TCHAR* pSocketName;
		if (Socket == ESosedSocket::SS_Hand)
		{
			pObject->GetFlatComponent()->SetMode(EFlatMode::FM_SosedHand);
			pSocketName = *pObject->GetFlatComponent()->Handle.SosedSocket;
		}
		else
		{
			pObject->GetFlatComponent()->SetMode(EFlatMode::FM_SosedBelt);
			pSocketName = TEXT("belt");
		}
		pObject->GetRootComponent()->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, pSocketName);
		pObject->SetIsInSosedHand(true);
	}
	return true;
}

bool ASosed::DoRelease(AFlatActor* pObject)
{
	if (pObject)
	{
		if (pObject == GetFlat(ESosedSocket::SS_Hand))
		{
			return DoRelease(ESosedSocket::SS_Hand, pObject);
		}
		if (pObject == GetFlat(ESosedSocket::SS_Belt))
		{
			return DoRelease(ESosedSocket::SS_Belt, pObject);
		}
	}
	return false;
}

bool ASosed::DoRelease(ESosedSocket Socket, AFlatActor* pObject)
{
	if (!m_Objects.Contains(Socket))
	{
		return false;
	}
	AFlatActor** ppObject = m_Objects.Find(Socket);
	if (pObject && pObject != *ppObject)
	{
		return false;
	}
	(*ppObject)->DetachRootComponentFromParent(true);
	(*ppObject)->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
	m_Objects.Remove(Socket);
	(*ppObject)->SetIsInSosedHand(false);
	return true;
}

AFlatActor* ASosed::GetFlat(ESosedSocket Socket)
{
	if (m_Objects.Contains(Socket))
	{
		return *m_Objects.Find(Socket);
	}
	return NULL;
}

void ASosed::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	UBehavior* pBehavior = GetBehavior();
	if (pBehavior)
	{
		if (!pBehavior->OnAnimNotify(pNotify, pAnimation) && pBehavior->m_pParent)
		{
			pBehavior->m_pParent->NotifyAnim(pNotify, pAnimation);
		}
	}
}

void ASosed::OnAnimationStep()
{
	if (m_fStepTime > 0.1f)
	{
		m_fStepTime = 0.0f;
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		const FVector vEnd = GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -1.1f);
		if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), vEnd, ECC_WorldStatic, Params))
		{
			if (Hit.GetActor() && !Hit.GetActor()->GetClass()->IsChildOf<ALandscape>())
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sounds.StepSound, GetActorLocation());
			}
		}
	}
}

void ASosed::Listen(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	if ((m_HeardSound.Location - Location).Size() >= 100.0f)
	{
		m_HeardSound = FHeardSound(pActor, Location, Sound, 3.0f);
		UBehavior* pBehavior = GetBehavior();
		if (!pBehavior->OnListen(Sound, Location, pActor) && pBehavior->m_pParent)
		{
			pBehavior->m_pParent->NotifyNoise(Sound, Location, pActor);
		}
	}
}

void ASosed::NotifyHide(AActor* pPlace)
{
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(this);
	IgnoreActors.Add(m_pHuman);
	if (ALogicVolume::Check(EVolumeType::VT_NoVisible, pPlace) && ALogicVolume::Check(EVolumeType::VT_NoVisible, m_pHuman))
	{
		m_nHideZone = 0;
	}
	else if (m_fUnseenTime >= 0.5f)
	{
		m_nHideZone = m_nHumanZone;
	}
	else
	{
		m_nHideZone = 3;
	}
}

FSharedConstNavQueryFilter ASosed::CreateQueryFilter(uint8 nMode)
{
	AController* pController = Controller;
	const ANavigationData* pNavData = GetWorld()->GetNavigationSystem()->GetNavDataForProps(pController->GetNavAgentPropertiesRef());
	TSubclassOf<UNavigationQueryFilter> FilterClass;
	switch (nMode)
	{
	case 0:
		FilterClass = UNavQueryFilterStatic::StaticClass();
		break;
	case 1:
		FilterClass = UNavQueryFilterDynamic::StaticClass();
		break;
	default:
		FilterClass = UNavQueryFilterDynamic::StaticClass();
		break;
	}
	return UNavigationQueryFilter::GetQueryFilter(*pNavData, FilterClass);
}

FSharedConstNavQueryFilter ASosed::CreateHouseQueryFilter()
{
	const ANavigationData* Data = GetWorld()->GetNavigationSystem()->GetNavDataForProps(GetNavAgentPropertiesRef());
	FSharedNavQueryFilter Filter = CreateQueryFilter(0)->GetCopy();
	const int32 DoorArea = Data->GetAreaID(UNavArea_Door::StaticClass());
	if (DoorArea >= 0) Filter->SetAreaCost((uint8)DoorArea, 1.0f);
	return Filter;
}

bool ASosed::CanReachTaskLocation(const FVector& Location)
{
	if (ALogicVolume::Check(EVolumeType::VT_HumanHouse, Location) ||
		ALogicVolume::Check(EVolumeType::VT_NoVisible, Location)) return false;
	UNavigationSystem* Nav = GetWorld()->GetNavigationSystem();
	ANavigationData* Data = Nav ? Nav->GetNavDataForProps(GetNavAgentPropertiesRef()) : nullptr;
	if (!Data) return false;
	FSharedConstNavQueryFilter Filter = CreateHouseQueryFilter();
	FNavLocation Goal;
	if (!Nav->ProjectPointToNavigation(Location, Goal, FVector(80.0f, 80.0f, 150.0f), Data, Filter)) return false;
	FPathFindingQuery Query(*this, *Data, GetActorLocation(), Goal.Location, Filter);
	Query.SetAllowPartialPaths(false);
	const FPathFindingResult Result = Nav->FindPathSync(GetNavAgentPropertiesRef(), Query);
	return Result.IsSuccessful() && Result.Path.IsValid() && !Result.Path->IsPartial();
}

bool ASosed::ProjectPoint(const FVector& vPoint, FVector& vResult)
{
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, vPoint, FVector(vPoint.X, vPoint.Y, vPoint.Z - 10000.0f), ECC_WorldStatic, FCollisionQueryParams::DefaultQueryParam))
	{
		FNavLocation NavLocation;
		UNavigationSystem* pNavigation = GetWorld()->GetNavigationSystem();
		if (pNavigation->ProjectPointToNavigation(Hit.ImpactPoint, NavLocation, FVector::ZeroVector, pNavigation->GetMainNavData(FNavigationSystem::DontCreate), NULL))
		{
			vResult = NavLocation.Location;
			return true;
		}
	}
	return false;
}

FHeardSound::FHeardSound(AActor* InActor, const FVector& InLocation, const FSound& InSound, float InTime)
	: pActor(InActor)
	, Location(InLocation)
	, Time(InTime)
	, Sound(InSound)
{
}

FHeardSound::FHeardSound()
	: pActor(NULL)
	, Location(FVector::ZeroVector)
	, Time(0.0f)
{
}

FScanResult::FScanResult()
	: m_fLoudness(0.0f)
	, m_vLocation(FVector::ZeroVector)
	, m_pObject(nullptr)
	, m_nType(0)
	, m_vObjectLocation(FVector::ZeroVector)
{
}

void ASosed::RotateTo(const FVector& vLocation)
{
	SetAngle((vLocation - GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
}

void ASosed::SetAngle(float fYaw)
{
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw = fYaw;
	SetActorRotation(Rotation);
}

bool ASosed::IsTargetReachable()
{
	if (!IsValid(m_pHuman) || GetWorld()->GetTimeSeconds() < m_fDirectChaseRetryTime) return false;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(m_pHuman);
	if (m_pHuman->GetCurrentItem())
	{
		Params.AddIgnoredActor(m_pHuman->GetCurrentItem());
	}
	if (GetFlat(ESosedSocket::SS_Hand))
	{
		Params.AddIgnoredActor(GetFlat(ESosedSocket::SS_Hand));
	}
	if (GetFlat(ESosedSocket::SS_Belt))
	{
		Params.AddIgnoredActor(GetFlat(ESosedSocket::SS_Belt));
	}
	FCollisionShape Shape = FCollisionShape::MakeCapsule(GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.8f);
	float fUp = GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.2f;
	FHitResult Hit;
	if (!GetWorld()->SweepSingleByChannel(Hit, GetActorLocation() + FVector(0.0f, 0.0f, fUp), m_pHuman->GetActorLocation() + FVector(0.0f, 0.0f, fUp), FRotator::ZeroRotator.Quaternion(), GetCapsuleComponent()->GetCollisionObjectType(), Shape, Params) &&
		!ALogicVolume::Check(EVolumeType::VT_NoVisible, m_pHuman))
	{
		FNavLocation NavLocation;
		UNavigationSystem* pNavigation = GetWorld()->GetNavigationSystem();
		if (pNavigation->ProjectPointToNavigation(m_pHuman->GetActorLocation(), NavLocation, FVector::ZeroVector, pNavigation->GetMainNavData(FNavigationSystem::DontCreate), NULL))
		{
			return true;
		}
	}
	return false;
}
