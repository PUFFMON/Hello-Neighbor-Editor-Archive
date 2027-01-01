#pragma once

#include "HNTypes.h"
#include "FlatStatics.generated.h"

class ACameraActor;
class AFlatActor;
class AMatineeActor;

UCLASS()
class HELLONEIGHBORREBORN_API UFlatStatics : public UObject
{
	GENERATED_BODY()

public:

	static void PlaySound(UWorld* pWorld, const FSound& Sound, AFlatActor* pActor, bool bPlay, const FVector& SoundLocation, bool bNotifySosed, const FVector& NoiseLocation);

	static AFlatActor* FindActor(const FString& Name);

	static float CalcDistance(const FVector& A, const FVector& B);
	static int32 CalcWalls(UWorld* pWorld, const FVector& From, const FVector& To);
	template<class T> static T* FindNearest(const FString& Tag, const FVector& Location, const TArray<T*>* pIgnore);
	template<class T> static T* FindNearest(const FString& Tag, const FVector& Location, T* pIgnore);
	template<class T> static T* FindNearest(const FString& Tag, AActor* pActor, T* pIgnore);

	static float DiffAngle(float A, float B);
	static float Random(float Max);
	static float Random(float Min, float Max);
	static int32 RandomInt(int32 Max);
	static bool RandBool();

	static void PlayMatinee(AMatineeActor* pMatinee, ACameraActor* pCamera);
	static void HideMatinee(ACameraActor* pCamera, bool bMove);

	static FVector2D ScreenCenter();
	static float ScreenCenterX();
	static float ScreenCenterY();
	static FVector2D ScreenSize();
	static float ScreenSizeX();
	static float ScreenSizeY();
};
