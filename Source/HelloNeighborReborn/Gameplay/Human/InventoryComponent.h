#pragma once

#include "HNTypes.h"
#include "InventoryComponent.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	virtual void InitializeComponent() override;

	void Add(AFlatActor* item, int32 index);

	TArray<AFlatActor*> items;
};