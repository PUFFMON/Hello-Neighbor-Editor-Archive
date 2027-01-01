// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bulb.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/BulbHolder.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ABulb::ABulb()
{
	m_bStartGame = false;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &ABulb::OnApply);
	FlatComponent->OnChangeModeDelegate.AddUObject(this, &ABulb::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
	m_BoundBoxLight.SetNum(9);
}

void ABulb::BeginPlay()
{
	Super::BeginPlay();
	CalculateBoundBox();
	if (BulbHolder)
	{
		ULightComponent* pLight = nullptr;
		GetLight(pLight);
		if (pLight)
		{
			pLight->SetCastShadows(BulbHolder->BulbCastShadow);
		}
	}
}

void ABulb::PostBeginPlay()
{
	ElectricComponent->UpdateConnections();
	if (HasElectricity())
	{
		OnLight();
	}
	else
	{
		OffLight();
	}
}

void ABulb::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	m_bStartGame = true;
}

void ABulb::ChangeConnection()
{
	Super::ChangeConnection();
	if (HasElectricity())
	{
		OnLight();
	}
	else
	{
		OffLight();
	}
}

bool ABulb::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	ABulbHolder* pBulbHolder = Cast<ABulbHolder>(pTarget);
	if (pBulbHolder)
	{
		SetBulbHolder(pBulbHolder);
		return true;
	}
	return false;
}

void ABulb::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (BulbHolder && oldMode == EFlatMode::FM_Fixed && newMode != oldMode)
	{
		for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); ++i)
		{
			ABulbHolder* pBulbHolder = Cast<ABulbHolder>(ElectricComponent->m_ConnectTo[i]);
			if (pBulbHolder)
			{
				ElectricComponent->DisconnectFrom(pBulbHolder);
			}
		}
		BulbHolder = nullptr;
		ChangeConnection();
	}
}

void ABulb::SetBulbHolder(ABulbHolder* _BulbHolder)
{
	for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); ++i)
	{
		ABulbHolder* pBulbHolder = Cast<ABulbHolder>(ElectricComponent->m_ConnectTo[i]);
		if (pBulbHolder)
		{
			ElectricComponent->DisconnectFrom(pBulbHolder);
		}
	}
	BulbHolder = _BulbHolder;
	if (BulbHolder)
	{
		ULightComponent* pLight = nullptr;
		GetLight(pLight);
		if (pLight)
		{
			pLight->SetCastShadows(BulbHolder->BulbCastShadow);
		}
		const FRotator Rotation = BulbHolder->GetActorRotation() + BulbHolder->BulbDeltaRotation;
		SetActorLocation(BulbHolder->GetActorLocation() + Rotation.RotateVector(BulbHolder->BulbDeltaLocation));
		SetActorRotation(BulbHolder->GetActorRotation() + BulbHolder->BulbDeltaRotation);
		ElectricComponent->ConnectTo(BulbHolder);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

#if WITH_EDITOR
void ABulb::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("BulbHolder"))
	{
		SetBulbHolder(BulbHolder);
	}
	Super::PostEditChangeProperty(e);
}
#endif

bool ABulb::IsSosedVisible()
{
	if (!m_bStartGame)
	{
		return false;
	}
	ULightComponent* pLight = nullptr;
	GetLight(pLight);
	ASosed* pSosed = ASosed::FindSosed();
	if (!pLight || !pSosed)
	{
		return false;
	}
	const FVector vSosedPos = pSosed->GetActorLocation();
	if (pLight->AffectsPrimitive(pSosed->GetCapsuleComponent()))
	{
		FCollisionQueryParams params;
		params.bTraceComplex = true;
		params.AddIgnoredActor(this);
		params.AddIgnoredActor(pSosed);
		if (!GetWorld()->LineTraceTestByChannel(pLight->GetComponentLocation(), vSosedPos, ECC_Visibility, params))
		{
			return true;
		}
	}
	// The neighbor sees a corner of the lit space.
	for (int32 i = 0; i < 8; ++i)
	{
		FHitResult hit;
		FCollisionQueryParams params;
		params.AddIgnoredActor(pSosed);
		if (!GetWorld()->LineTraceSingleByChannel(hit, vSosedPos, m_BoundBoxLight[i], ECC_PhysicsBody, params))
		{
			return true;
		}
	}
	return false;
}

void ABulb::OnLight()
{
	LightOn();
	if (m_bStartGame && FindHumanChangeActor())
	{
		ChangeState(CS_CHANGE1);
	}
}

void ABulb::OffLight()
{
	LightOff();
	if (m_bStartGame && FindHumanChangeActor())
	{
		ChangeState(CS_CHANGE1);
	}
}

void ABulb::CalculateBoundBox()
{
	float fRadius = 1.0f;
	ULightComponent* pLight = nullptr;
	GetLight(pLight);
	// our addition: the game would crash here with one of its four unfinished bulbs that have no light
	if (!pLight)
	{
		return;
	}
	const FVector vPos = pLight->GetComponentLocation();
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(hit, vPos, vPos - FVector(0.0f, 0.0f, 10000.0f), ECC_PhysicsBody, params))
	{
		USpotLightComponent* pSpot = Cast<USpotLightComponent>(pLight);
		if (pSpot)
		{
			fRadius = FVector::Dist(hit.ImpactPoint, vPos) * FMath::Sin(FMath::DegreesToRadians(pSpot->OuterConeAngle));
		}
		m_BoundBoxLight[8] = (hit.ImpactPoint + vPos) * 0.5f;
		m_BoundBoxLight[0] = FVector(vPos.X + fRadius, vPos.Y + fRadius, vPos.Z);
		m_BoundBoxLight[1] = FVector(vPos.X + fRadius, vPos.Y - fRadius, vPos.Z);
		m_BoundBoxLight[2] = FVector(vPos.X - fRadius, vPos.Y - fRadius, vPos.Z);
		m_BoundBoxLight[3] = FVector(vPos.X - fRadius, vPos.Y + fRadius, vPos.Z);
		m_BoundBoxLight[4] = FVector(vPos.X + fRadius, vPos.Y + fRadius, hit.ImpactPoint.Z);
		m_BoundBoxLight[5] = FVector(vPos.X + fRadius, vPos.Y - fRadius, hit.ImpactPoint.Z);
		m_BoundBoxLight[6] = FVector(vPos.X - fRadius, vPos.Y - fRadius, hit.ImpactPoint.Z);
		m_BoundBoxLight[7] = FVector(vPos.X - fRadius, vPos.Y + fRadius, hit.ImpactPoint.Z);
		const FVector vCenter = (hit.ImpactPoint + vPos) * 0.5f;
		for (int32 i = 0; i < 8; ++i)
		{
			if (GetWorld()->LineTraceSingleByChannel(hit, vCenter, m_BoundBoxLight[i], ECC_PhysicsBody, params))
			{
				m_BoundBoxLight[i] = hit.ImpactPoint;
			}
		}
	}
}
