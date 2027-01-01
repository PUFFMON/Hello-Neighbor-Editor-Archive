// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"

ASosedAIController::ASosedAIController(const FObjectInitializer& oi)
	: Super(oi.SetDefaultSubobjectClass<USosedPathFollowingComponent>(TEXT("PathFollowingComponent")))
{
}
