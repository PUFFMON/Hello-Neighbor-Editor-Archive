// ATrap: size 0x540 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Trap.generated.h"

class AActor;
class AFlatActor;
class UActionComponent;
class UAnimationAsset;
class UStaticMesh;
class UStaticMeshComponent;

// A mantrap: open it catches what touches it (the Neighbor's behavior decides for him: UBehavior::InTrap, the player
// is held: AHuman::MakeTrapped, an object stays attached); closed, using it (or the Neighbor, CheckEnable) opens it
// again. The Neighbor sets traps (UBehTrap, ASosed::SetTrap).
UCLASS()
class HELLONEIGHBORREBORN_API ATrap : public AFlatActor
{
	GENERATED_BODY()

public:
	ATrap();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Opens the trap when it is closed (true); the player opening it changes the object (m_nChangeStates)
	bool CheckEnable(ACharacter* pCharacter);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BaseMesh;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* LeftPart;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* RightPart;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* DefuseStaticMesh;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimInTrap;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStartReload;   // 0x508

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimEndReload;   // 0x510

	ETrapState m_eState;   // 0x518
	// What it holds: an object, or a character (the player, the Neighbor)
	AFlatActor* m_pGrabObject;   // 0x520
	ACharacter* m_pGrabCharacter;   // 0x528
	// Who opened it last
	ACharacter* m_pOpener;   // 0x530
	// 0x538 - 0x540: never set or read

private:
	// Bound to ActionComponent: opens the closed trap (turned upright, 10 higher)
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);


public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AFlatActor* GetGrabObject() const;   // flags 0x54020401, parms 0x8

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<ETrapState> GetTrapState() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsGrabActor(AActor* Actor) const;   // flags 0x54020401, parms 0x10

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetGrabObject(AActor* Object);   // flags 0x04020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTrapState(ETrapState NewState);   // flags 0x04020401, parms 0x1
};
