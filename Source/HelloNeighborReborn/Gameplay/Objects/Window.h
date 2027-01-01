// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Window.generated.h"

class AActor;
class ANavLinkProxy;
class ASosed;
class UAnimationAsset;
class UDestructibleMesh;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AWindow : public AFlatActor
{
	GENERATED_BODY()

public:
	AWindow();
	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	virtual void RefreshGameData() override;
	bool GetCrashed(int32 index);
	void SetCrashed(int32 index, bool _crashed, bool bySosed);
	void SetBoarded(bool _boarded);
	FVector GetCenterPoint();
	void OnCollide(AActor* pObject, const FVector& normalImpulse, UPrimitiveComponent* pComponent);

	UStaticMeshComponent* GetGlass(int32 index);

	int32 GetGlassesCount();
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimCheck;

	struct FCollision
	{
		AActor* pActor;
		float timer;
		FCollision(AActor* _pActor, float _timer);
		FCollision();
	};

private:
	TArray<ANavLinkProxy*> pathProxys;
	ASosed* pSosed;
	bool longMode;
	TDoubleLinkedList<FCollision> collisions;
	bool initedPoints;
	TArray<bool> m_CrashedWindow;
};
