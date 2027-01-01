#include "HelloNeighborReborn.h"
#include "Framework/NativeAnimNotify.h"
#include "Gameplay/Sosed/Sosed.h"

UNativeAnimNotify::UNativeAnimNotify(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNativeAnimNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	Super::Notify(MeshComp, Animation);
	ASosed* pSosed = ASosed::FindSosed();
	if (pSosed)
	{
		pSosed->OnAnimNotify(this, Animation);
	}
}