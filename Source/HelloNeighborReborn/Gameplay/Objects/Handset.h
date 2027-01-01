// AHandset: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Handset.generated.h"

class APhone;
class UApplyComponent;
class UAudioComponent;
class UInteractiveComponent;
class USoundCue;
class UStaticMeshComponent;

// A telephone handset: picked up and used it calls the related phone (busy if that handset is in use), which rings
// until its handset is picked up; put back on its phone (used on it) it hangs up
UCLASS()
class HELLONEIGHBORREBORN_API AHandset : public AFlatActor
{
	GENERATED_BODY()

public:
	AHandset();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Puts the handset back on its phone (hangs up)
	void AttachToPhone();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* CallSound;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* BusySound;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound BellSound;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APhone* Phone;   // 0x508

	// 0: idle, 1: calling, 2: ringing, 3: talking, 4: busy
	int32 m_nState;   // 0x510
	float m_fTimer;   // 0x514

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	void OnInteract(AActor* pActor);
	void OnInteractEnd(AActor* pActor);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);

};
