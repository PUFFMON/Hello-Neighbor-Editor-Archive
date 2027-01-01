// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/World/AmbienceVolume.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/World/Music.h"

AAmbienceVolume::AAmbienceVolume()
{
	GetBrushComponent()->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	GetBrushComponent()->SetCollisionResponseToChannel(ECC_Flat, ECR_Ignore);
	OnActorBeginOverlap.AddDynamic(this, &AAmbienceVolume::SignOnBeginOverlap);
	OnActorEndOverlap.AddDynamic(this, &AAmbienceVolume::SignOnEndOverlap);
}

void AAmbienceVolume::SignOnBeginOverlap(AActor* OtherActor)
{
	AMusic* Music = Cast<AHuman>(OtherActor) ? FindFirstActor<AMusic>() : nullptr;
	if (Music)
	{
		Music->Place = Type == EAmbienceType::AT_HumanHouse ? MP_HumanHouse : MP_SosedHouse;
	}
}

void AAmbienceVolume::SignOnEndOverlap(AActor* OtherActor)
{
	AMusic* Music = Cast<AHuman>(OtherActor) ? FindFirstActor<AMusic>() : nullptr;
	if (Music)
	{
		Music->Place = MP_Street;
	}
}
