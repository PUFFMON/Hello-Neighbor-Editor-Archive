#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"

ASosedAIController::ASosedAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<USosedPathFollowingComponent>(TEXT("PathFollowingComponent")))
{
}