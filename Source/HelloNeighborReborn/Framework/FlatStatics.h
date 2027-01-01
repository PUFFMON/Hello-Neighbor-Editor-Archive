// UFlatStatics: size 0x30 in the original build, class flags 0x20100080, config Engine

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

	// Plays a sound at SoundLocation (bPlay) and lets the Neighbor hear it at NoiseLocation (bNotifySosed)
	static void PlaySound(UWorld* pWorld, const FSound& Sound, AFlatActor* pActor, bool bPlay, const FVector& SoundLocation, bool bNotifySosed, const FVector& NoiseLocation);

	// The (initialized) object of that name; saved games refer to objects by name
	static AFlatActor* FindActor(const FString& Name);

	// The distance between two locations along the floor: 3000 per floor between them, 1000 more when in different rooms
	static float CalcDistance(const FVector& A, const FVector& B);
	// The walls (big hits on the physics channel, 50 units apart) between two locations
	static int32 CalcWalls(UWorld* pWorld, const FVector& From, const FVector& To);
	// The nearest object of a class (with the tag, if any) on the level, but those ignored
	template<class T> static T* FindNearest(const FString& Tag, const FVector& Location, const TArray<T*>* pIgnore);
	template<class T> static T* FindNearest(const FString& Tag, const FVector& Location, T* pIgnore);
	template<class T> static T* FindNearest(const FString& Tag, AActor* pActor, T* pIgnore);

	// The angle from A to B (degrees, -180..180)
	static float DiffAngle(float A, float B);
	// A random number from 0 to Max
	static float Random(float Max);
	// A random number from Min to Max
	static float Random(float Min, float Max);
	// A random index below Max
	static int32 RandomInt(int32 Max);
	// True or false (rand() even)
	static bool RandBool();

	// A matinee watched from a camera: the view to the camera (its FOV free, fading on), the player hidden, his
	// movement and the cursor off, the matinee played from the start
	static void PlayMatinee(AMatineeActor* pMatinee, ACameraActor* pCamera);
	// The view back to the player after a matinee (bMove: the player moved to the camera, his eyes at its height,
	// looking its way), FOV 90, fading off, the player shown, his movement and the cursor back
	static void HideMatinee(ACameraActor* pCamera, bool bMove);

	// The screen resolution of the game user settings (read once) and its center
	static FVector2D ScreenCenter();
	static float ScreenCenterX();
	static float ScreenCenterY();
	static FVector2D ScreenSize();
	static float ScreenSizeX();
	static float ScreenSizeY();

};
