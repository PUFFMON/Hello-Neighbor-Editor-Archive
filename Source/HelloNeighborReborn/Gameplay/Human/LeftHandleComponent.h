#pragma once

#include "HNTypes.h"
#include "LeftHandleComponent.generated.h"

class AFlatActor;
class AHuman;

struct FLeftHandleIgnore
{
	AFlatActor* pActor;
	float fTime;
};

UCLASS()
class HELLONEIGHBORREBORN_API ULeftHandleComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULeftHandleComponent();

	virtual void InitializeComponent() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void HangTo(AFlatActor* pActor, bool bInstant);
	void Drop(bool bInventory, int32 Slot);
	AFlatActor* GetTarget();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float KeepHeight;

	AHuman* pHuman;
	AFlatActor* m_pTarget;
	int32 m_nState;
	float m_fDown;
	float m_fSway;
	float m_fBouncePhase;
	float m_fBounceHeight;
	float m_fHeight;
	int32 m_nSlot;
	TDoubleLinkedList<FLeftHandleIgnore> m_IgnoreActors;
};
