// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Shark.h"
#include "Framework/Util.h"
#include "Gameplay/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"

AShark::AShark()
{
 StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
 StaticMeshComponent->SetCanEverAffectNavigation(false);
 StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
 StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
 StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
 RootComponent = StaticMeshComponent;
 WaterComponent->Reaction = EWaterReaction::WR_Ignore;
 FlatComponent->Type = EFlatType::FT_Physic;
 FlatComponent->Mode = EFlatMode::FM_Hold;
}

void AShark::BeginPlay()
{
 AFlatActor::BeginPlay();

 pWater = nullptr;
 pHuman = nullptr;
 timer = 0.0f;
}

AWater* AShark::FindWater()
{
 for (TObjectIterator<AWater> It; It; ++It)
 {
  if (It->IsActorInitialized() && It->GetPrimitiveComponent()->Bounds.GetBox().Intersect(GetPrimitiveComponent()->Bounds.GetBox()) && It->Mode == EWaterMode::WM_Liquid)
  {
   return *It;
  }
 }
 return nullptr;
}

FVector AShark::GetRandPoint()
{
 const FBox Box = pWater->GetPrimitiveComponent()->Bounds.GetBox();
 return FVector(RandFloat(Box.Min.X, Box.Max.X), RandFloat(Box.Min.Y, Box.Max.Y), Box.Max.Z - 50.0f);
}

void AShark::MoveToPoint(const FVector& point)
{
	targetPoint = point;
}

void AShark::Tick(float DeltaSeconds)
{
 AFlatActor::Tick(DeltaSeconds);

 pWater = FindWater();
 if (pWater && (FlatComponent->Mode == EFlatMode::FM_Free || FlatComponent->Mode == EFlatMode::FM_Hold))
 {
  if (FlatComponent->Mode != EFlatMode::FM_Hold)
  {
   FlatComponent->SetMode(EFlatMode::FM_Hold);
  }
  bool bHunt = false;
  if (!pHuman)
  {
   pHuman = AHuman::FindHuman();
  }
  if (pHuman)
  {
   const FBox WaterBox = pWater->GetPrimitiveComponent()->Bounds.GetBox();
   const FBox HumanBox = pHuman->GetCapsuleComponent()->Bounds.GetBox();
   const float fBorder = pHuman->GetCapsuleComponent()->GetScaledCapsuleRadius() * -3.0f;
   if (pWater->GetPrimitiveComponent()->Bounds.GetBox().IntersectXY(HumanBox) &&
    (WaterBox.ExpandBy(fBorder).IntersectXY(pHuman->GetCapsuleComponent()->Bounds.GetBox()) ||
    (pHuman->GetCapsuleComponent()->Bounds.GetBox().Min.Z < pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z &&
    pWater->GetPrimitiveComponent()->Bounds.GetBox().Min.Z < pHuman->GetCapsuleComponent()->Bounds.GetBox().Max.Z)))
   {
    targetPoint = pHuman->GetActorLocation();
    targetPoint.Z = pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 5.0f;
    bHunt = true;
   }
  }
  FBox SharkBox = GetPrimitiveComponent()->Bounds.GetBox();
  SharkBox = SharkBox.ExpandBy(-SharkBox.GetSize() * 0.25f);
  if (pHuman && pHuman->GetState() != EHumanState::ES_DEATH && pHuman->GetCapsuleComponent()->Bounds.GetBox().Intersect(SharkBox))
  {
   pHuman->Die(GetActorLocation());
  }
  if (!pHuman || pHuman->GetState() != EHumanState::ES_DEATH)
  {
   FVector vDirection = targetPoint - GetActorLocation();
   vDirection.Z = 0.0f;
   vDirection.Normalize();
   const FRotator rTarget = vDirection.Rotation();
   const float fDelta = DiffAnglesDeg(GetActorRotation().Yaw, rTarget.Yaw);
   const float fTurnSpeed = bHunt ? 360.0f : 120.0f;
   if (FMath::Abs(fDelta) >= fTurnSpeed * DeltaSeconds)
   {
    SetActorRotation(FRotator(GetActorRotation().Pitch, GetActorRotation().Yaw + copysignf(1.0f, fDelta) * fTurnSpeed * DeltaSeconds, GetActorRotation().Roll));
   }
   else
   {
    SetActorRotation(FRotator(GetActorRotation().Pitch, rTarget.Yaw, GetActorRotation().Roll));
   }
   FVector vForward = GetActorRotation().Vector();
   vForward.Z = 0.0f;
   vForward.Normalize();
   const float fSpeed = bHunt ? 600.0f : 300.0f;
   FVector vLocation = GetActorLocation() + vForward * fSpeed * DeltaSeconds;
   vLocation.Z = pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 5.0f;
   SetActorLocation(vLocation);
   const FBox Water = pWater->GetPrimitiveComponent()->Bounds.GetBox();
   const FVector vActor = GetActorLocation();
   const FBox Shark = GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-vActor);
   FVector vInside = vActor;
   if (vActor.X + Shark.Min.X < Water.Min.X)
   {
    vInside.X = Water.Min.X - Shark.Min.X;
   }
   else if (vActor.X + Shark.Max.X > Water.Max.X)
   {
    vInside.X = Water.Max.X - Shark.Max.X;
   }
   if (vActor.Y + Shark.Min.Y < Water.Min.Y)
   {
    vInside.Y = Water.Min.Y - Shark.Min.Y;
   }
   else if (vActor.Y + Shark.Max.Y > Water.Max.Y)
   {
    vInside.Y = Water.Max.Y - Shark.Max.Y;
   }
   SetActorLocation(vInside);
   if (!bHunt)
   {
    timer -= DeltaSeconds;
    if (timer <= 0.0f)
    {
     timer = 2.0f;
     targetPoint = GetRandPoint();
    }
   }
  }
 }
}

