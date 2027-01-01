// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Umbrella.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

AUmbrella::AUmbrella()
{
	m_bOpen = false;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetCanEverAffectNavigation(false);
	RootComponent = StaticMesh;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &AUmbrella::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AUmbrella::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Load(pJsonObject);
	JSON::GetJsonValue(pJsonObject, TEXT("Lock"), m_bOpen);
	OnChangeState(m_bOpen);
}

void AUmbrella::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		return;
	}
	Super::Save(pJsonObject);
	JSON::SetJsonValue(pJsonObject, TEXT("Lock"), m_bOpen);
}

bool AUmbrella::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (Cast<AHuman>(pApplyMaker))
	{
		m_bOpen = !m_bOpen;
		OnChangeState(m_bOpen);
	}
	return false;
}

void AUmbrella::BeginPlay()
{
	Super::BeginPlay();
}

void AUmbrella::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
