// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Device.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Fork.h"

ADevice::ADevice()
{
	FlatComponent->Type = EFlatType::FT_Physic;

	FlatComponent->OnModeChanged.AddUObject(this, &ADevice::OnModeChanged);
}

void ADevice::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	const bool bInHand = NewMode == EFlatMode::FM_HandleHuman || NewMode == EFlatMode::FM_HandleSosed;
	for (AElectric* Parent : ElectricComponent->ElectricParents)
	{
		AFork* Fork = Cast<AFork>(Parent);
		if (!Fork)
		{
			continue;
		}
		if (!bInHand)
		{
			if (Fork->FlatComponent->Mode == EFlatMode::FM_Attached)
			{
				Fork->FlatComponent->SetMode(EFlatMode::FM_Free);
			}
		}
		else if (Fork->FlatComponent->Mode == EFlatMode::FM_Free)
		{
			// Carry the loose plug along, lying on top of the device
			const FBoxSphereBounds Bounds = GetRootPrimitive()->Bounds;
			const FBoxSphereBounds ForkBounds = Fork->GetRootPrimitive()->Bounds;
			const FVector ForkLocation = Fork->GetActorLocation();
			FVector Location = Bounds.Origin - (ForkBounds.Origin - ForkLocation);
			Location.Z = Bounds.Origin.Z + Bounds.BoxExtent.Z - (ForkBounds.Origin.Z - ForkBounds.BoxExtent.Z - ForkLocation.Z);
			Fork->SetActorLocation(Location);
			Fork->FlatComponent->SetMode(EFlatMode::FM_Attached);
			Fork->GetRootComponent()->AttachTo(GetRootPrimitive(), NAME_None, EAttachLocation::KeepWorldPosition);
		}
	}
}
