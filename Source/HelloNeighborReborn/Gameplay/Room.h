// ARoom: size 0x3D8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Room.generated.h"

class UBillboardComponent;
class ADoor;
class AWindow;
class UBoxComponent;

// A window of a room and the direction out of the room through it, size 0x18
struct FRoomWindow
{
	FVector Direction;   // 0x0
	AWindow* pWindow;   // 0x10

	FRoomWindow(const FVector& InDirection, AWindow* InWindow)
		: Direction(InDirection), pWindow(InWindow)
	{
	}

	bool operator==(const FRoomWindow& Other) const
	{
		return pWindow == Other.pWindow;
	}
};

// A room of the house: up to 5 regions (boxes); knows its doors and windows (found at BeginPlay)
UCLASS()
class HELLONEIGHBORREBORN_API ARoom : public AActor
{
	GENERATED_BODY()

public:
	ARoom();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// The rooms of the level (AHuman::BeginPlay)
	static TArray<ARoom*> m_Rooms;

	// The room containing a location (null: none)
	static ARoom* FindRoom(const FVector& Location);

	// The room the window belongs to
	static ARoom* FindRoom(AWindow* pWindow);
	TArray<ADoor*>& GetDoors();
	TArray<FRoomWindow>& GetWindows();
	int32 GetFloor();
	UBoxComponent* GetRegion(int32 Index);
	// The regions in use: the first ones bigger than 5 units
	int32 GetRegionsCount();
	// The door leads into the room
	bool HasDoor(ADoor* pDoor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBillboardComponent* SpriteComponent;   // 0x380

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region2;   // 0x390

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region3;   // 0x398

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region4;   // 0x3A0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region5;   // 0x3A8

	// The doors into the room
	TArray<ADoor*> m_Doors;   // 0x3B0
	TArray<FRoomWindow> m_Windows;   // 0x3C0
	// The regions in use (from BeginPlay)
	int32 m_nRegions;   // 0x3D0

};
