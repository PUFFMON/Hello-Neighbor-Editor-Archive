// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "AI/Navigation/NavAreas/NavArea.h"
#include "NavAreas.generated.h"

UENUM(BlueprintType)
enum class ENavAreaFlag : uint8
{
	Default,
	Door,
	Window,
	Mechanic,
	Block,
	Elevator,
	OutDoors,
	Long,
	WindowLong,
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Block : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Block();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Door : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Door();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Elevator : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Elevator();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Long : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Long();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Mechanic : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Mechanic();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_OutDoors : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_OutDoors();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_Window : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_Window();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavArea_WindowLong : public UNavArea
{
	GENERATED_BODY()

public:
	UNavArea_WindowLong();
};
