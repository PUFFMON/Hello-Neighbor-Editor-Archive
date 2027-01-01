#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTV.generated.h"

class AChair;
class ABed;
class ATV;
class ATumbler;

UCLASS()
class HELLONEIGHBORREBORN_API UBehTV : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTV();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	bool SearchSeat();

	ATV* m_pTV;
	ABed* m_pBed;
	AChair* m_pChair;
	ATumbler* m_pTumbler;
	int32 m_nCount;
	float m_fTime;
	FRotator m_rChair;
	bool m_bMoveChair;
	uint8 Pad_A8[0x28];
	void* m_pUnusedD0;
	uint8 Pad_D8[0x8];
	TArray<void*> m_UnusedE0;
	int32 m_nUnusedF0;
	bool m_bUnusedF4;
};
