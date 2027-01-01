// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "NavAreaHelper.generated.h"

UENUM()
enum class ENavAreaFlag : uint8
{
	Default,
	Door,
	DoorWithChair,
	DoorWithBucket,
	Window,
	Mechanic,
	Block,
	Elevator,
	OutDoors,
	Long,
	WindowLong,
	Jump,
};
