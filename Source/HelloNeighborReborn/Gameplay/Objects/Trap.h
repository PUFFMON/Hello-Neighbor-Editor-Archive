#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Trap.generated.h"

class AActor;
class AFlatActor;
class UActionComponent;
class UAnimationAsset;
class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ATrap : public AFlatActor
{
	GENERATED_BODY()

public:
	ATrap();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	bool CheckEnable(ACharacter* pCharacter);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BaseMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* LeftPart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* RightPart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* DefuseStaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimInTrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStartReload;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimEndReload;

	ETrapState m_eState;
	AFlatActor* m_pGrabObject;
	ACharacter* m_pGrabCharacter;
	ACharacter* m_pOpener;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AFlatActor* GetGrabObject() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<ETrapState> GetTrapState() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsGrabActor(AActor* Actor) const;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetGrabObject(AActor* Object);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetTrapState(ETrapState NewState);
};
