#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehProto.h"

UBehProto::UBehProto()
{
	m_strName = TEXT("BehProto");
}

void UBehProto::OnMatineeEnd()
{
	Finish(SUCCESS_CODE);
}
