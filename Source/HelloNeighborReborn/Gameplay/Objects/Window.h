#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Window.generated.h"

class ANavLinkProxy;
class ASosed;
class UAnimationAsset;
class UDestructibleMesh;
class UStaticMeshComponent;

struct FWindowHit
{
	AActor* pActor;
	float fTime;
};

UCLASS()
class HELLONEIGHBORREBORN_API AWindow : public AFlatActor
{
	GENERATED_BODY()

public:
	AWindow();

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;

	void OnCrash(AActor* pActor, const FVector& NormalImpulse, UPrimitiveComponent* pComponent);
	void SetBoarded(bool bNewBoarded);
	void SetCrashed(int32 Index, bool bCrashed, bool bBySosed);
	bool GetCrashed(int32 index);
	UStaticMeshComponent* GetGlass(int32 Index);
	int32 GetGlassesCount();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* GlassMeshComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* BoardMeshComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDestructibleMesh* GlassDestructibleMesh3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBoarded;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCrashed3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaCenterPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimCheck;

	TArray<ANavLinkProxy*> m_NavLinks;
	ASosed* m_pSosed;
	bool m_bNoLinks;
	TDoubleLinkedList<FWindowHit> m_HitActors;
	bool m_bPointsBuilt;
	bool m_bSavedBoarded[2];
	bool m_bSavedCrashed1[2];
	bool m_bSavedCrashed2[2];
	bool m_bSavedCrashed3[2];

private:
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
