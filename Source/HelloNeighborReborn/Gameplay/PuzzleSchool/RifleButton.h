#pragma once

#include "Gameplay/Objects/Switcher.h"
#include "RifleButton.generated.h"

class ACockshot;
class ARifleScoreboard;
class UBoxComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARifleButton : public ASwitcher
{
	GENERATED_BODY()

public:
	ARifleButton();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Back1Zone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Back2Zone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundAward> Awards;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundData> Rounds;

	int32 m_nState;
	float m_fTimer;
	int32 m_nTarget;
	int32 m_nRound;
	TArray<ACockshot*> m_Cockshots;
	ARifleScoreboard* m_pScoreboard;
};
