// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "AttacherComponent.generated.h"

class AFlatActor;
class APhysicsConstraintActor;
class UProperty;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UAttacherComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAttacherComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	AFlatActor* ParentFlat;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	TArray<AFlatActor*> ChildrenFlat;

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	AFlatActor* GetFlatActor();
	void AttachTo(AFlatActor* pObject);
	void Detach();
	bool IsAttaching();
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	APhysicsConstraintActor* pConstraint;
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
	void OnDestroy();
};
