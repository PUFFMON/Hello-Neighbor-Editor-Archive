// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Sosed/Sosed.h"

FScanResult::FScanResult()
	: m_fValue(0.0f)
	, m_vPos(FVector::ZeroVector)
	, m_pObject(nullptr)
	, m_eType(UNKNOWN)
	, m_vVisiblePoint(FVector::ZeroVector)
{
}

UNeighborTask::UNeighborTask()
	: m_eStatus(STATUS_CHECKOBJECT)
	, m_bResetPatrul(false)
{
}

UNeighborTask::UNeighborTask(const FScanResult& Object)
	: m_ScanStruct(Object)
	, m_eStatus(STATUS_CHECKOBJECT)
	, m_bResetPatrul(false)
{
}

FListenSound::FListenSound()
	: m_pSource(nullptr)
	, m_vLocation(FVector::ZeroVector)
	, m_fTimerReset(0.0f)
{
}

FListenSound::FListenSound(AFlatActor* pSource, const FVector& vLocation, const FSound& Sound, float fTime)
	: m_pSource(pSource)
	, m_vLocation(vLocation)
	, m_fTimerReset(fTime)
	, m_Sound(Sound)
{
}

UNativeAnimNotify::UNativeAnimNotify(const FObjectInitializer& Obj)
	: Super(Obj)
{
}

void UNativeAnimNotify::Notify(USkeletalMeshComponent* pMeshComp, UAnimSequenceBase* pAnimation)
{
	Super::Notify(pMeshComp, pAnimation);
	if (ASosed* pSosed = ASosed::FindSosed())
	{
		pSosed->OnAnimNotify(this, pAnimation);
	}
}
