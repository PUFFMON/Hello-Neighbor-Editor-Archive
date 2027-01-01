// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleStand.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"

ARifleStand::ARifleStand()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	ElectricComponent->bLocalElectricity = false;
	ElectricComponent->bGenerator = true;
	FlatComponent->Type = EFlatType::FT_Static;

	ElectricComponent->OnTurnOn.BindUObject(this, &ARifleStand::OnTurnOn);
	ElectricComponent->OnTurnOff.BindUObject(this, &ARifleStand::OnTurnOff);
}

void ARifleStand::OnTurnOn()
{
	Items.Reset();
	for (AElectric* Child : ElectricComponent->ElectricChilds)
	{
		if (Child && !Child->IsA(ARifleButton::StaticClass()))
		{
			FRifleStandItem Item;
			FMemory::Memzero(Item);
			Item.Item = Child;
			Items.Add(Item);
			Child->ElectricComponent->bLocalElectricity = false;
			Child->ElectricComponent->Restore();
		}
	}
	if (Items.Num() == 0)
	{
		return;
	}

	// One after the other in a random order; the last one flickers
	TArray<int32> Left;
	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		Left.Add(Index);
	}
	int32 Last = 0;
	for (int32 Order = 0; Left.Num() > 0; ++Order)
	{
		const int32 Random = FMath::Rand() % Left.Num();
		Last = Left[Random];
		Left.RemoveAt(Random);
		Items[Last].Time = Order * 0.5f + (FMath::FRand() + 1.0f) * 0.3f;
		Items[Last].Count = 0;
		Items[Last].State = 2;
	}
	Items[Last].Count = 4;
}

void ARifleStand::OnTurnOff()
{
}

void ARifleStand::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!ElectricComponent->bLocalElectricity || !ElectricComponent->HasPower())
	{
		return;
	}

	for (FRifleStandItem& Item : Items)
	{
		if (Item.State != 1 && Item.State != 2)
		{
			continue;
		}
		Item.Time -= DeltaSeconds;
		if (Item.Time > 0.0f)
		{
			continue;
		}

		UElectricComponent* Electric = Item.Item->ElectricComponent;
		if (Item.State == 2)
		{
			Electric->bLocalElectricity = true;
			Electric->Restore();
			if (Item.Count <= 0)
			{
				Item.State = 0;
				continue;
			}
			Item.State = 1;
			--Item.Count;
		}
		else
		{
			Electric->bLocalElectricity = false;
			Electric->Restore();
			Item.State = 2;
		}
		Item.Time = (FMath::FRand() + 1.0f) * 0.05f;
	}
}
