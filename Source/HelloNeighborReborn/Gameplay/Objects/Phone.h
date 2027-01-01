// APhone: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Phone.generated.h"

class AHandset;
class UStaticMeshComponent;

// A telephone with its handset (the blueprints ring it and link it to the RelationPhone)
UCLASS()
class HELLONEIGHBORREBORN_API APhone : public AFlatActor
{
	GENERATED_BODY()

public:
	APhone();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector HandsetDeltaLocation;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator HandsetDeltaRotation;   // 0x4DC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APhone* RelationPhone;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AHandset* Handset;   // 0x4F0

};