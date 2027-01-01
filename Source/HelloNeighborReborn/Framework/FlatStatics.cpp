#include "HelloNeighborReborn.h"
#include "Framework/FlatStaticsTemplates.h"
#include "GameFramework/GameUserSettings.h"
#include "Camera/CameraActor.h"
#include "Matinee/MatineeActor.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Room.h"
#include "Gameplay/Objects/Stereo.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "UMG/Cursor.h"

AFlatActor* UFlatStatics::FindActor(const FString& Name)
{
	for (TGameObjectIterator<AFlatActor> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetName() == Name)
		{
			return *It;
		}
	}
	return nullptr;
}

FVector2D UFlatStatics::ScreenCenter()
{
	return FVector2D(ScreenSizeX() * 0.5f, ScreenSizeY() * 0.5f);
}

float UFlatStatics::ScreenCenterX()
{
	return ScreenSizeX() * 0.5f;
}

float UFlatStatics::ScreenCenterY()
{
	return ScreenSizeY() * 0.5f;
}

FVector2D UFlatStatics::ScreenSize()
{
	return FVector2D(ScreenSizeX(), ScreenSizeY());
}

static FIntPoint HNViewportSize()
{
	if (GEngine && GEngine->GameViewport && GEngine->GameViewport->Viewport)
	{
		const FIntPoint Size = GEngine->GameViewport->Viewport->GetSizeXY();
		if (Size.X > 0 && Size.Y > 0)
		{
			return Size;
		}
	}
	return GEngine ? GEngine->GetGameUserSettings()->GetScreenResolution() : FIntPoint(1280, 720);
}

float UFlatStatics::ScreenSizeX()
{
	return (float)HNViewportSize().X;
}

float UFlatStatics::ScreenSizeY()
{
	return (float)HNViewportSize().Y;
}

float UFlatStatics::DiffAngle(float A, float B)
{
	float fDelta = fmodf(B - A + 180.0f, 360.0f) - 180.0f;
	if (fDelta > 180.0f)
	{
		return fDelta + -360.0f;
	}
	if (fDelta < -180.0f)
	{
		fDelta += 360.0f;
	}
	return fDelta;
}

float UFlatStatics::Random(float Max)
{
	return FMath::FRand() * Max;
}

float UFlatStatics::Random(float Min, float Max)
{
	return FMath::FRandRange(Min, Max);
}

int32 UFlatStatics::RandomInt(int32 Max)
{
	return FMath::Rand() % Max;
}

void UFlatStatics::PlaySound(UWorld* pWorld, const FSound& Sound, AFlatActor* pActor, bool bPlay, const FVector& SoundLocation, bool bNotifySosed, const FVector& NoiseLocation)
{
	if (bPlay)
	{
		UGameplayStatics::PlaySoundAtLocation(pWorld, Sound.Sound, SoundLocation);
	}
	ASosed* pSosed;
	if (bNotifySosed && (pSosed = ASosed::FindSosed()) != nullptr && !ALogicVolume::Check(EVolumeType::VT_NoVisible, NoiseLocation))
	{
		if (pActor && (pActor == pSosed->GetFlat(ESosedSocket::SS_Hand) || pActor == pSosed->GetFlat(ESosedSocket::SS_Belt)))
		{
			return;
		}
		bool bHeard = true;
		AStereo* pStereo = FindNearest<AStereo>(FString(), NoiseLocation, Cast<AStereo>(pActor));
		if (pStereo)
		{
			UElectricComponent* pElectric = pStereo->GetElectricComponent();
			if (pElectric->m_bEnabled && pElectric->IsGenerator())
			{
				bHeard = true;
				if (FVector::Dist(pStereo->GetCenter(), NoiseLocation) <= pStereo->Radius)
				{
					bHeard = false;
				}
			}
		}
		AStereo* pSosedStereo = FindNearest<AStereo>(FString(), pSosed, Cast<AStereo>(pActor));
		if (pSosedStereo)
		{
			UElectricComponent* pElectric = pSosedStereo->GetElectricComponent();
			if (pElectric->m_bEnabled && pElectric->IsGenerator() && FVector::Dist(pSosedStereo->GetCenter(), pSosed->GetActorLocation()) <= pSosedStereo->Radius)
			{
				return;
			}
		}
		if (bHeard)
		{
			float fHearDistance;
			if (Sound.Category == ESoundCategory::FSC_Silent)
			{
				fHearDistance = pSosed->Head.SilentDistance;
			}
			else if (Sound.Category == ESoundCategory::FSC_Loud)
			{
				fHearDistance = pSosed->Head.LoudDistance;
			}
			else
			{
				fHearDistance = FLT_MAX;
			}
			int32 nWalls = CalcWalls(pWorld, NoiseLocation, pSosed->GetActorLocation());
			float fDistance = FVector::Dist(NoiseLocation, pSosed->GetActorLocation());
			if (nWalls > 0)
			{
				fDistance += 100.0f;
				nWalls--;
			}
			if (nWalls * 300.0f + fDistance <= fHearDistance && pSosed->GetBehavior())
			{
				pSosed->Listen(Sound, NoiseLocation, pActor);
			}
		}
	}
}

float UFlatStatics::CalcDistance(const FVector& A, const FVector& B)
{
	float fDistance = FMath::Sqrt(FMath::Pow(A.X - B.X, 2.0f) + FMath::Pow(A.Y - B.Y, 2.0f));
	ARoom* pRoomA = ARoom::FindRoom(A);
	ARoom* pRoomB = ARoom::FindRoom(B);
	int32 nFloorA = 0;
	if (pRoomA)
	{
		nFloorA = pRoomA->GetFloor();
	}
	int32 nFloorB = 0;
	if (pRoomB)
	{
		nFloorB = pRoomB->GetFloor();
	}
	return FMath::Abs(nFloorA - nFloorB) * 3000.0f + fDistance + (pRoomA == pRoomB ? 0.0f : 1000.0f);
}

int32 UFlatStatics::CalcWalls(UWorld* pWorld, const FVector& From, const FVector& To)
{
	int32 nWalls = 0;
	FVector Direction = (To - From).GetSafeNormal();
	FVector Start = From;
	float fDistance = FVector::Dist(From, To);
	FHitResult Hit;
	bool bHit = pWorld->LineTraceSingleByChannel(Hit, Start, To, ECC_PhysicsBody);
	while (bHit)
	{
		if (Hit.GetActor())
		{
			FVector Size = Hit.GetActor()->GetRootComponent()->Bounds.GetBox().GetSize();
			if (Size.Z > 150.0f && (Size.X > 150.0f || Size.Y > 150.0f))
			{
				nWalls++;
			}
		}
		FVector NewStart = Hit.ImpactPoint + Direction * 50.0f;
		fDistance -= FVector::Dist(NewStart, Start);
		if (fDistance <= 0.0f)
		{
			return nWalls;
		}
		Start = NewStart;
		Hit = FHitResult();
		bHit = pWorld->LineTraceSingleByChannel(Hit, Start, To, ECC_PhysicsBody);
	}
	return nWalls;
}

bool UFlatStatics::RandBool()
{
	return rand() % 2 == 0;
}

void UFlatStatics::PlayMatinee(AMatineeActor* pMatinee, ACameraActor* pCamera)
{
	AHuman* pHuman = AHuman::FindHuman();
	if (!pHuman || !pMatinee || !pCamera || !Cast<APlayerController>(pHuman->GetController()))
	{
		return;
	}
	Cast<APlayerController>(pHuman->GetController())->SetViewTarget(pCamera);
	Cast<APlayerController>(pHuman->GetController())->PlayerCameraManager->UnlockFOV();
	Cast<APlayerController>(pHuman->GetController())->PlayerCameraManager->bEnableFading = true;
	pHuman->GetCharacterMovement()->Deactivate();
	pHuman->SetActorHiddenInGame(true);
	if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Hide();
	pMatinee->SetPosition(0.0f, true);
	pMatinee->Play();
}

void UFlatStatics::HideMatinee(ACameraActor* pCamera, bool bMove)
{
	AHuman* pHuman = AHuman::FindHuman();
	if (!pHuman || !Cast<APlayerController>(pHuman->GetController()))
	{
		return;
	}
	Cast<APlayerController>(pHuman->GetController())->SetViewTarget(pHuman);
	if (bMove)
	{
		FRotator Rotation(0.0f, pCamera->GetActorRotation().Yaw, 0.0f);
		float fEyeHeight = pHuman->Camera->GetComponentLocation().Z - 10.0f - pHuman->GetActorLocation().Z;
		FVector vLocation = pCamera->GetActorLocation();
		pHuman->SetActorLocation(FVector(vLocation.X, vLocation.Y, vLocation.Z - fEyeHeight));
		pHuman->SetActorRotation(Rotation);
		pHuman->GetController()->SetControlRotation(Rotation);
	}
	Cast<APlayerController>(pHuman->GetController())->PlayerCameraManager->SetFOV(90.0f);
	Cast<APlayerController>(pHuman->GetController())->PlayerCameraManager->bEnableFading = false;
	pHuman->GetCharacterMovement()->Activate(false);
	pHuman->SetActorHiddenInGame(false);
	if (UCursor* pHNCursor = UCursor::GetInstance()) pHNCursor->Show();
}
