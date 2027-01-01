// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "InteractiveComponent.generated.h"


DECLARE_DELEGATE_OneParam(FOnInteract, AActor*);

UENUM(BlueprintType)
enum class EInteractiveType : uint8
{
	IT_HandleOnly,
	IT_HandleAndInventory,
	IT_Independent,
};

UCLASS()
class HELLONEIGHBORREBORN_API UInteractiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractiveComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InteractiveComponent")
	EInteractiveType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InteractiveComponent")
	bool bInteract;

	/** Switched on. */
	FOnInteract OnInteractOn;

	/** Switched off. */
	FOnInteract OnInteractOff;

	/** The state the item was placed with. */
	bool bDefaultInteract;

	virtual void BeginPlay() override;

	void SetInteract(AActor* User, bool bNewInteract);
};
