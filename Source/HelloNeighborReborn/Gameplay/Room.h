#pragma once

#include "HNTypes.h"
#include "Room.generated.h"

class UBillboardComponent;
class ADoor;
class AWindow;
class UBoxComponent;

struct FRoomWindow
{
	FVector Direction;
	AWindow* pWindow;

	FRoomWindow(const FVector& InDirection, AWindow* InWindow)
		: Direction(InDirection), pWindow(InWindow)
	{
	}

	bool operator==(const FRoomWindow& Other) const
	{
		return pWindow == Other.pWindow;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API ARoom : public AActor
{
	GENERATED_BODY()

public:
	ARoom();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	static TArray<ARoom*> m_Rooms;

	static ARoom* FindRoom(const FVector& Location);

	static ARoom* FindRoom(AWindow* pWindow);
	TArray<ADoor*>& GetDoors();
	TArray<FRoomWindow>& GetWindows();
	int32 GetFloor();
	UBoxComponent* GetRegion(int32 Index);
	int32 GetRegionsCount();
	bool HasDoor(ADoor* pDoor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Region5;

	TArray<ADoor*> m_Doors;
	TArray<FRoomWindow> m_Windows;
	int32 m_nRegions;
};
