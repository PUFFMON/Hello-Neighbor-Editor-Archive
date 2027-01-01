// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Handset.generated.h"

class AActor;
class APhone;
class UApplyComponent;
class UAudioComponent;
class UInteractiveComponent;
class UPrimitiveComponent;
class UProperty;
class USoundCue;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AHandset : public AFlatActor
{
	GENERATED_BODY()

public:
	AHandset();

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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void BaseMode();
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif
	enum E_STATE
	{
		ES_NONE,
		ES_CALL_OUT,
		ES_CALL_IN,
		ES_SAY,
		ES_ERROR,
	};

private:
	E_STATE state;
	float soundNotifyTimer;
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	void OnInteractBegin(AActor* pInteractMaker);
	void OnInteractEnd(AActor* pInteractMaker);
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
};
