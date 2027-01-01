#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleStand.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ARifleStand::ARifleStand()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;
}

void ARifleStand::BeginPlay()
{
	AElectric::BeginPlay();
}

void ARifleStand::Tick(float DeltaSeconds)
{
	AElectric::Tick(DeltaSeconds);
	if (GetElectricComponent()->IsElectricity())
	{
		for (int32 i = 0; i < m_Blinks.Num(); i++)
		{
			if (m_Blinks[i].nState == 2)
			{
				m_Blinks[i].fTime -= DeltaSeconds;
				if (m_Blinks[i].fTime <= 0.0f)
				{
					m_Blinks[i].pActor->GetElectricComponent()->SetLightOn(true);
					if (m_Blinks[i].nCount < 1)
					{
						m_Blinks[i].nState = 0;
					}
					else
					{
						m_Blinks[i].nState = 1;
						m_Blinks[i].nCount--;
						m_Blinks[i].fTime = UFlatStatics::Random(0.05f, 0.1f);
					}
				}
			}
			else if (m_Blinks[i].nState == 1)
			{
				m_Blinks[i].fTime -= DeltaSeconds;
				if (m_Blinks[i].fTime <= 0.0f)
				{
					m_Blinks[i].pActor->GetElectricComponent()->SetLightOn(false);
					m_Blinks[i].nState = 2;
					m_Blinks[i].fTime = UFlatStatics::Random(0.05f, 0.1f);
				}
			}
		}
	}
}
