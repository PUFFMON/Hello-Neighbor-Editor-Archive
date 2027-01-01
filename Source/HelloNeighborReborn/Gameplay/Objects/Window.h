// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Containers/List.h"
#include "Window.generated.h"

class ASosed;
class ANavLinkProxy;
class UDestructibleMesh;
class UStaticMeshComponent;

struct FWindowHit
{
	AFlatActor* Item;
	float Time;
};

UCLASS()
class HELLONEIGHBORREBORN_API AWindow : public AFlatActor
{
	GENERATED_BODY()

public:
	AWindow();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginDestroy() override;

	void SetBoarded(bool bNewBoarded);

	/** Breaks or repairs a pane (0 to 2). */
	void SetCrashed(int32 Pane, bool bNewCrashed, bool bBySosed);

	void HitByItem(AFlatActor* Item, const FVector& Impulse, UPrimitiveComponent* HitComponent);

	FVector GetCenterPoint() const;
	UStaticMeshComponent* GetPane(int32 Pane) const;
	void SpawnNavLinks();

	void SaveWindowState(int32 Slot);
	void LoadWindowState(int32 Slot, bool bReset);
	void CompareWindowState(int32 Slot, bool& bSame);
	void SerializeWindow(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* GlassMeshComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* GlassMeshComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* GlassMeshComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* BoardMeshComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* BoardMeshComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UStaticMeshComponent* BoardMeshComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UDestructibleMesh* GlassDestructibleMesh1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UDestructibleMesh* GlassDestructibleMesh2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	UDestructibleMesh* GlassDestructibleMesh3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	bool bBoarded;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	bool bCrashed1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	bool bCrashed2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	bool bCrashed3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	FVector DeltaCenterPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Window")
	FSound Sound;

	/** Ways through the panes, only while the neighbour hunts. */
	TArray<ANavLinkProxy*> NavLinks;
	/** The neighbour of this level. */
	ASosed* Sosed;
	bool bNoNavLinks;
	/** Items that just broke a pane. They can not break the next one for 0.7 seconds. */
	TDoubleLinkedList<FWindowHit> RecentHits;
	/** The two remembered states, see UHelperComponent. */
	bool bSavedBoarded[2];
	bool bSavedCrashed1[2];
	bool bSavedCrashed2[2];
	bool bSavedCrashed3[2];
};
