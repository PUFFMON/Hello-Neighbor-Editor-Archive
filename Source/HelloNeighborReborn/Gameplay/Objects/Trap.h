// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Trap.generated.h"

class AActor;
class ACharacter;
class ASosed;
class UAnimationAsset;
class UPrimitiveComponent;
class UStaticMesh;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum ETrapState
{
	TS_OPEN UMETA(DisplayName = "Open"),
	TS_CLOSE UMETA(DisplayName = "Close"),
	TS_OPENING UMETA(DisplayName = "Opening"),
	TS_CLOSING UMETA(DisplayName = "Closing"),
	TS_GRAB UMETA(DisplayName = "Garb"),
	TS_CLOSING_GRAB UMETA(DisplayName = "ClosingGarb"),
};

UCLASS()
class HELLONEIGHBORREBORN_API ATrap : public AFlatActor
{
	GENERATED_BODY()

public:
	ATrap();
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;

	UFUNCTION(BlueprintPure, Category = "Trap", meta = (DisplayName = "GetTrapState"))
	ETrapState GetTrapState() const;

	UFUNCTION(BlueprintCallable, Category = "Trap", meta = (DisplayName = "SetTrapState"))
	void SetTrapState(ETrapState NewState);

	UFUNCTION(BlueprintCallable, Category = "Trap", meta = (DisplayName = "SetGrabObject"))
	void SetGrabObject(AActor* Object);

	UFUNCTION(BlueprintPure, Category = "Trap", meta = (DisplayName = "GetGrabObject"))
	AFlatActor* GetGrabObject() const;

	UFUNCTION(BlueprintPure, Category = "Trap", meta = (DisplayName = "IsGrabActor"))
	bool IsGrabActor(AActor* Actor) const;

	bool Charge(ACharacter* pChargeCharacter);
	void ChargeNeighbor(ASosed* pNeighbor);
	const FVector& GetChargePos() const { return m_vChargePos; }
	const ACharacter* GetChargeCharacter() const { return m_pChargeCharacter; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap", meta = (DisplayName = "Base Mesh"))
	UStaticMeshComponent* BaseMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap", meta = (DisplayName = "Left Part"))
	UStaticMeshComponent* LeftPart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap", meta = (DisplayName = "Right Part"))
	UStaticMeshComponent* RightPart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap")
	UStaticMesh* DefuseStaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap|Animation")
	UAnimationAsset* AnimInTrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap|Animation")
	UAnimationAsset* AnimStartReload;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap|Animation")
	UAnimationAsset* AnimEndReload;


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	ETrapState m_eState;
	AFlatActor* m_pGrabObject;
	ACharacter* m_pGrabCharacter;
	ACharacter* m_pChargeCharacter;
	FVector m_vChargePos;
};
