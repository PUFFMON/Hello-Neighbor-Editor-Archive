// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "FlatComponent.generated.h"

class AActor;
class AFlatActor;
class ASosed;
class UAnimSequence;
class UMaterialInterface;
class UPrimitiveComponent;
class USoundCue;
class UTexture2D;

UENUM(BlueprintType)
enum class EFlatRestore : uint8
{
	FR_Never,
	FR_Always,
};

USTRUCT()
struct FSwapMaterial
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SwapMaterial")
	int32 index;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SwapMaterial")
	UMaterialInterface* Material;

};

USTRUCT()
struct FSound
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	ESoundCategory Category;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* Sound;

};

USTRUCT()
struct FFlatHandleData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	FRotator Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	FString SosedSocket;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	FName HumanSocket;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	bool IsTwoHands;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	UAnimSequence* AnimPickFinish;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	UAnimSequence* AnimHolding;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	UAnimSequence* AnimPrepareThrow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Handle")
	UAnimSequence* AnimThrow;

	FFlatHandleData()
	{
		SosedSocket = TEXT("stool");
		HumanSocket = TEXT("Skt_None");
		IsTwoHands = false;
		AnimPickFinish = nullptr;
		AnimHolding = nullptr;
		AnimPrepareThrow = nullptr;
		AnimThrow = nullptr;
	}
};

USTRUCT()
struct FSosedPoint
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	float DeltaRotationYaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FString AnimName;

};

USTRUCT()
struct FLocrot
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locrot")
	FVector Location;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locrot")
	FRotator Rotation;

};

USTRUCT()
struct FPhysicsProperties
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PhysicsProperties")
	bool bCanBeMagnetted;

	FPhysicsProperties() { bCanBeMagnetted = false; }
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UFlatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFlatComponent();

	DECLARE_MULTICAST_DELEGATE_TwoParams(FChangeModeEvent, EFlatMode, EFlatMode);
	DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnHitDelegate, AActor*, FVector const&, FHitResult const&);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	EFlatMode Mode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	FFlatHandleData Handle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	EFlatType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	UTexture2D* ItemIcon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	TArray<FSosedPoint> SosedPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	EFlatRestore Restore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	FSound CollideSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	FPhysicsProperties PhysicsProperties;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	bool bIgnorePawns;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flat")
	bool bIgnoreChannelFlat;

	FChangeModeEvent OnChangeModeDelegate;
	FChangeModeEvent OnWillChangeModeDelegate;
	FOnHitDelegate OnHitDelegate;
	bool bTemp;
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "FlatComponent", meta = (DisplayName = "SetFlatMode"))
	void SetMode(EFlatMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "FlatComponent", meta = (DisplayName = "SetFlatType"))
	void SetFlatType(EFlatType NewType);

	void SetDefferedMode(EFlatMode newMode, float time);
	void SetDefferedVelocity(const FVector& velocity, float time);
	void SetDefferedAngularVelocity(const FVector& velocity, float time);
	AFlatActor* GetFlatActor();
	void LikeFree();
	void WakeupNeighbors();

private:
	FVector CalcSonLocation(ASosed* pSosed, int32 index);

public:
	FVector CalcSonLocation(int32 index);
	FVector CalcSonLocation(ASosed* pSosed);
	float CalcSonRotationYaw(int32 index);
	float CalcSonRotationYaw(ASosed* pSosed);
	void CalcSetSon(const FVector& worldLocation, float worldRotationYaw, int32 index);
	void CalcAddSon(const FVector& worldLocation, float worldRotationYaw);
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	void SetType(EFlatType eType);
	void OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit);
	int32 CalcNearSon(ASosed* pSosed);
	EFlatMode defferedMode;
	float deferredModeTime;
	FVector defferedVelocity;
	float defferedVelocityTime;
	FVector defferedAngularVelocity;
	float defferedAngularVelocityTime;
	float defaultLinearDamping;
	float defaultAngularDamping;
	TMap<UPrimitiveComponent*, bool> defaultNavAffect;
};
