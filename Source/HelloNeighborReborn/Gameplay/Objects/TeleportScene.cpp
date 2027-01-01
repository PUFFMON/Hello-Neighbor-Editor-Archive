// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/TeleportScene.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "HelloNeighborRebornGameMode.h"

ATeleportScene::ATeleportScene()
{
	PrimaryActorTick.bCanEverTick = false;
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ATeleportScene::OnBeginOverlap);
	RootComponent = BoxComponent;
	SpawnPoint = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpawnPoint"));
	SpawnPoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ATeleportScene::BeginPlay()
{
	Super::BeginPlay();
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
}

void ATeleportScene::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& OverlapInfo)
{
	AHuman* pHuman = AHuman::FindHuman();
	if (Other == pHuman && !NameScene.IsNone())
	{
		pHuman->SetTeleport(this);
		OnLoadLevel(NameScene);
		AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		if (pGameMode)
		{
			pGameMode->OpenLevel(NameScene, true, SaveParams);
		}
	}
}
