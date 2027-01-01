// AGlue: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Glue.generated.h"

class UStaticMeshComponent;

// Glue the Neighbor throws (ASosed::OnThrowGlue): a character in it moves at a third of the speed
UCLASS()
class HELLONEIGHBORREBORN_API AGlue : public AFlatActor
{
	GENERATED_BODY()

public:
	AGlue();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	EGlueState m_eGlueState;   // 0x4D8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void BeginOverlapCharacter(ACharacter* Character) const;   // flags 0x44020401, parms 0x8

	UFUNCTION(BlueprintCallable, Category = "Default")
	void EndOverlapCharacter(ACharacter* Character) const;   // flags 0x44020401, parms 0x8

	UFUNCTION(BlueprintPure, Category = "Default")
	EGlueState GetGlueState() const { return m_eGlueState; }   // flags 0x54020401, parms 0x1

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetGlueState(EGlueState State) { m_eGlueState = State; }   // flags 0x04020401, parms 0x1
};
