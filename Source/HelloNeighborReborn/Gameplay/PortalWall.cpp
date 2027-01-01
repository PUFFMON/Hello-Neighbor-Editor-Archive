#include "HelloNeighborReborn.h"
#include "Gameplay/PortalWall.h"
#include "Gameplay/PortalCamera.h"
#include "Gameplay/Human/Human.h"
#include "Framework/FlatStatics.h"

APortalWall::APortalWall()
{
	PrimaryActorTick.bCanEverTick = true;
	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Camera = nullptr;
}

void APortalWall::BeginPlay()
{
	Super::BeginPlay();

	Texture = NewObject<UTextureRenderTarget2D>(this);
	Texture->InitAutoFormat(UFlatStatics::ScreenSizeX(), UFlatStatics::ScreenSizeY());
	Texture->OverrideFormat = PF_FloatRGB;
	Texture->bNeedsTwoCopies = false;
	Texture->AddressX = TA_Wrap;
	Texture->AddressY = TA_Wrap;
	Texture->ClearColor = FLinearColor::Black;
	Texture->UpdateResourceImmediate();

	Material = UMaterialInstanceDynamic::Create(GetStaticMeshComponent()->GetMaterial(0), nullptr);
	Material->SetTextureParameterValue(TEXT("Texture"), Texture);
	GetStaticMeshComponent()->SetMaterial(0, Material);

	m_pHuman = AHuman::FindHuman();
	if (m_pHuman && ToWall)
	{
		FRotator Rotation = (-ToWall->ArrowComponent->GetComponentRotation().Vector()).ToOrientationRotator();
		m_DeltaRotation = Rotation - m_pHuman->GetCameraRotation() - FRotator(0.0f, 90.0f, 0.0f);
	}
}

void APortalWall::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!m_pHuman)
	{
		return;
	}
	if (!ToWall)
	{
		return;
	}

	// the camera behind ToWall renders while the player is near one of the walls
	if (FVector::Dist(GetRootComponent()->Bounds.GetBox().GetCenter(), m_pHuman->GetActorLocation()) < 300.0f ||
		FVector::Dist(ToWall->GetRootComponent()->Bounds.GetBox().GetCenter(), m_pHuman->GetActorLocation()) < 300.0f)
	{
		if (!Camera)
		{
			Camera = GetWorld()->SpawnActor<APortalCamera>();
			Camera->GetCaptureComponent2D()->TextureTarget = Texture;
			Camera->Wall = this;
			Camera->m_DeltaRotation = m_DeltaRotation;
		}
	}
	else if (Camera)
	{
		Camera->Destroy();
		Camera = nullptr;
	}

	// the player touching the wall comes out at ToWall
	FVector Location = m_pHuman->GetActorLocation();
	FBox Box = GetRootComponent()->Bounds.GetBox();
	FVector Point;
	for (int32 i = 0; i < 3; i++)
	{
		Point[i] = FMath::Clamp(Location[i], Box.Min[i], Box.Max[i]);
	}
	if (FVector::Dist(Location, Point) < 10.0f)
	{
		FRotator Rotation = (-ToWall->ArrowComponent->GetComponentRotation().Vector()).ToOrientationRotator();
		m_pHuman->SetActorLocation(TeleportLocation(Point) + Rotation.Vector() * 20.0f);
		m_pHuman->GetController()->SetControlRotation(Rotation + (m_pHuman->GetCameraRotation() - ArrowComponent->GetComponentRotation()));
		m_pHuman->OnHumanEvent.Broadcast(HE_ThroughPortal);
	}
}

void APortalWall::Destroyed()
{
	Super::Destroyed();
	if (ToWall && ToWall->IsValidLowLevel() && !ToWall->IsPendingKill())
	{
		ToWall->ToWall = nullptr;
	}
	if (Camera && Camera->IsValidLowLevel() && !Camera->IsPendingKill())
	{
		Camera->Destroy();
	}
}

FVector APortalWall::TeleportLocation(const FVector& Location)
{
	if (!ToWall)
	{
		return FVector::ZeroVector;
	}
	FRotator Rotation = (-ToWall->ArrowComponent->GetComponentRotation().Vector()).ToOrientationRotator();
	FTransform From(ArrowComponent->GetComponentRotation(), GetActorLocation());
	FTransform To(Rotation, ToWall->GetActorLocation());
	return To.TransformPosition(From.Inverse().TransformPosition(Location));
}
