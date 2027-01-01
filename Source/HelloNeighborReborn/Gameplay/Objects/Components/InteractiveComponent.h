// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "InteractiveComponent.generated.h"

class AActor;
class AFlatActor;

UENUM(BlueprintType)
enum class EInteractiveType : uint8
{
	IT_HandleOnly UMETA(DisplayName = "HandleOnly"),
	IT_HandleAndInventory UMETA(DisplayName = "HandleAndInventory"),
	IT_Independent UMETA(DisplayName = "Independent"),
	IT_PressOnly UMETA(DisplayName = "PressOnly"),
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UInteractiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractiveComponent();

	DECLARE_DELEGATE_OneParam(FInteractEvent, AActor*);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interactive")
	EInteractiveType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interactive")
	bool bInteract;

	FInteractEvent OnInteractBeginDelegate;
	FInteractEvent OnInteractEndDelegate;
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void SetInteract(AActor* pInteractMaker, bool interact);
	AFlatActor* GetFlatActor();

private:
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
};
