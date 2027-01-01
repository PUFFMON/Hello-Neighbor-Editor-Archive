// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PortalWall.h"
#include "Gameplay/PortalCamera.h"
#include "Gameplay/Human/Human.h"
#include "Framework/Util.h"

APortalWall::APortalWall()
{
	PrimaryActorTick.bCanEverTick = true;
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ToWall = nullptr;
	Material = nullptr;
	Texture = nullptr;
	Camera = nullptr;
	startRotation = FRotator::ZeroRotator;
	pHuman = nullptr;
}

void APortalWall::Destroyed()
{
	Super::Destroyed();
	if (IsValid(ToWall) && ToWall->IsValidLowLevel())
	{
		ToWall->ToWall = nullptr;
	}
	if (IsValid(Camera) && Camera->IsValidLowLevel())
	{
		Camera->Destroy();
	}
}

/** The rotation the arrow points away from. */
static FRotator InverseRotation(const UArrowComponent* pArrow)
{
	return (-pArrow->GetComponentRotation().Vector()).Rotation();
}

void APortalWall::BeginPlay()
{
	Super::BeginPlay();
	Texture = NewObject<UTextureRenderTarget2D>(this);
	Texture->InitAutoFormat(FMath::Max(1, (int32)ScreenGetSizeX()), FMath::Max(1, (int32)ScreenGetSizeY()));
	Texture->OverrideFormat = PF_A16B16G16R16;
	Texture->bForceLinearGamma = false;
	Texture->AddressX = TA_Wrap;
	Texture->AddressY = TA_Wrap;
	Texture->UpdateResourceImmediate(true);
	Material = UMaterialInstanceDynamic::Create(GetStaticMeshComponent()->GetMaterial(0), nullptr);
	if (Material)
	{
		Material->SetTextureParameterValue(TEXT("Texture"), Texture);
		GetStaticMeshComponent()->SetMaterial(0, Material);
	}
	pHuman = AHuman::FindHuman();
	if (pHuman && ToWall)
	{
		const FRotator Inverse = (-ToWall->ArrowComponent->GetComponentRotation().Vector()).Rotation();
		const FRotator CameraRotation = pHuman->GetCameraRotation();
		startRotation = FRotator(CameraRotation.Pitch - Inverse.Pitch, CameraRotation.Yaw - Inverse.Yaw - 90.0f, CameraRotation.Roll - Inverse.Roll);
	}
}

void APortalWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!pHuman || !ToWall)
	{
		return;
	}
	const FVector HumanLocation = pHuman->GetActorLocation();
	const FBox WallBox = RootComponent->Bounds.GetBox();
	const FBox ToBox = ToWall->GetRootComponent()->Bounds.GetBox();
	const bool bNear = FVector::DistSquared(HumanLocation, WallBox.GetCenter()) < 90000.0f || FVector::DistSquared(HumanLocation, ToBox.GetCenter()) < 90000.0f;
	if (!bNear)
	{
		if (Camera)
		{
			Camera->Destroy();
			Camera = nullptr;
		}
	}
	else if (!Camera)
	{
		Camera = GetWorld()->SpawnActor<APortalCamera>();
		if (Camera)
		{
			Camera->GetCaptureComponent2D()->TextureTarget = Texture;
			Camera->Wall = this;
			Camera->SetStartRotation(startRotation);
		}
	}
	const FVector HumanPoint = HumanLocation;
	const FVector WallPoint = WallBox.GetClosestPointTo(HumanPoint);
	if (FVector::DistSquared(HumanPoint, WallPoint) >= 100.0f)
	{
		return;
	}
	const FRotator Inverse = InverseRotation(ToWall->ArrowComponent);
	pHuman->SetActorLocation(Teleport(HumanPoint) + Inverse.Vector() * 20.0f);
	if (pHuman->Controller)
	{
		pHuman->Controller->SetControlRotation(pHuman->Controller->GetControlRotation() - ArrowComponent->GetComponentRotation() + Inverse);
	}
	pHuman->OnHumanEvent.Broadcast(EHumanEvent::HE_ThroughPortal);
}

FVector APortalWall::Teleport(const FVector& point)
{
	if (!ToWall)
	{
		return FVector::ZeroVector;
	}
	const FTransform From(ArrowComponent->GetComponentRotation(), GetActorLocation());
	const FTransform To(InverseRotation(ToWall->ArrowComponent), ToWall->GetActorLocation());
	return To.TransformPosition(From.InverseTransformPosition(point));
}

FVector APortalWall::Teleport2(const FVector& Param)
{
	// Declared in the original, but no code for it is left in the game.
	return Teleport(Param);
}

#if WITH_EDITOR
void APortalWall::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("ToWall") && ToWall && ToWall->ToWall == this)
	{
		ToWall->ToWall = nullptr;
	}
	Super::PreEditChange(e);
}

void APortalWall::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("ToWall") && ToWall)
	{
		if (ToWall != this)
		{
			ToWall->ToWall = this;
		}
		else
		{
			ToWall = nullptr;
		}
	}
	Super::PostEditChangeProperty(e);
}
#endif
