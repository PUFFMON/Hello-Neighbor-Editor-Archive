// AFirework: size 0x530 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Firework.generated.h"

class UActionComponent;
class UAudioComponent;
class UParticleSystem;
class UParticleSystemComponent;
class UStaticMeshComponent;

// A firework: the action lights it (lying free: sparks, the prepare sound); after DelayTime it explodes (Explode, the
// explode sound, the firework gone); the Neighbor within Radius sees it (SF_Firework: stunned for a while, UBehStun)
// unless a big object (over 150 high and 150 wide) is in between
UCLASS()
class HELLONEIGHBORREBORN_API AFirework : public AFlatActor
{
	GENERATED_BODY()

public:
	AFirework();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DelayTime;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StunTime;   // 0x4E4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Radius;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* Explode;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* Sparks;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound PrepareSound;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound ExplodeSound;   // 0x510

	// The time to the explosion (below 0: not lit)
	float m_fTime;   // 0x520
	// Lit by the Neighbor
	bool m_bBySosed;   // 0x524
	// The sparks while lit
	UParticleSystemComponent* m_pSparks;   // 0x528

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	// Whether an actor hides the explosion: its bounds over 150 high and over 150 along X or Y
	static bool CheckHide(AActor* pActor);
};
