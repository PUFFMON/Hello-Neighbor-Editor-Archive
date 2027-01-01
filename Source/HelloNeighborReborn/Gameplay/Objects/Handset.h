// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Handset.generated.h"

class APhone;
class UApplyComponent;
class UAudioComponent;
class UInteractiveComponent;
class USoundCue;
class UStaticMeshComponent;

enum EHandsetState
{
	HS_Idle,
	HS_Calling,
	HS_Ringing,
	HS_Talking,
	HS_Busy,
};

UCLASS()
class HELLONEIGHBORREBORN_API AHandset : public AFlatActor
{
	GENERATED_BODY()

public:
	AHandset();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Puts the handset back on its phone. */
	void HangUp();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnInteractOn(AActor* User);
	void OnInteractOff(AActor* User);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

	/** The handset of the phone this one is connected to, or nullptr. */
	AHandset* GetOtherHandset() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	USoundCue* CallSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	USoundCue* BusySound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	FSound BellSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handset")
	APhone* Phone;

	EHandsetState State;
	/** Time until the neighbour hears the bell again. */
	float SoundTime;
};
