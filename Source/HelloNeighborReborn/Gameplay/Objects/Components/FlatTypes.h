// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "FlatTypes.generated.h"

UENUM(BlueprintType)
enum class EFlatMode : uint8
{
	FM_Free UMETA(DisplayName = "Free"),
	FM_Delete UMETA(DisplayName = "Delete"),
	FM_Fixed UMETA(DisplayName = "Fixed"),
	FM_Suspend UMETA(DisplayName = "Suspend"),
	FM_HumanHand UMETA(DisplayName = "HumanHand"),
	FM_SosedHand,
	FM_SosedBelt UMETA(DisplayName = "SosedBelt"),
	FM_Inventory UMETA(DisplayName = "Inventory"),
	FM_FixedNoCollision,
	FM_HoldNoCollision,
	FM_None,
	FM_Hold UMETA(DisplayName = "Hold"),
};

UENUM(BlueprintType)
enum class EFlatType : uint8
{
	FT_Physic UMETA(DisplayName = "Physic"),
	FT_Static UMETA(DisplayName = "Static"),
	FT_Movable UMETA(DisplayName = "Movable"),
};

UENUM(BlueprintType)
enum class ESoundCategory : uint8
{
	FSC_Silent UMETA(DisplayName = "Silent"),
	FSC_Loud UMETA(DisplayName = "Loud"),
	FSC_Danger UMETA(DisplayName = "Danger"),
};

UENUM(BlueprintType)
enum class EVisibleLevel : uint8
{
	VL_None UMETA(DisplayName = "None"),
	VL_Green UMETA(DisplayName = "Green"),
	VL_Yellow UMETA(DisplayName = "Yellow"),
	VL_Red UMETA(DisplayName = "Red"),
};

UENUM(BlueprintType)
enum class EWaterMode : uint8
{
	WM_Liquid UMETA(DisplayName = "Liquid"),
	WM_Ice UMETA(DisplayName = "Ice"),
	WM_Disabled UMETA(DisplayName = "Disabled"),
};
