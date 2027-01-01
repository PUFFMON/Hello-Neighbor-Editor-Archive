// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Gameplay/Human/HumanHelpStruct.h"
#include "Room.generated.h"

class ADoor;
class AWindow;
class UBillboardComponent;
class UBoxComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARoom : public AActor
{
	GENERATED_BODY()

public:
	ARoom();
	struct FWindow
	{
		FVector outDirection;
		AWindow* pWindow;
		FWindow(AWindow* Param0, FVector Param1)
		{
			pWindow = Param0;
			outDirection = Param1;
		}
		FWindow()
		{
			pWindow = nullptr;
			outDirection = FVector::ZeroVector;
		}
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBoxComponent* Region;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBoxComponent* Region2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBoxComponent* Region3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBoxComponent* Region4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
	UBoxComponent* Region5;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UBoxComponent* GetRegion(int32 index);

	int32 GetRegionsCount() const { return m_nCountRegions; }
	int32 GetFloor();
	TArray<ADoor*>& GetDoors();
	TArray<FWindow>& GetWindows();
	FWindow* FindWindow(AWindow* pWindow);
	bool IsMyDoor(ADoor* pDoor) const;

private:
	TArray<ADoor*> doors;
	TArray<FWindow> windows;
	int32 m_nCountRegions;
};
