// UBehSetCamera: size 0xA8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSetCamera.generated.h"

class AVideoCamera;

// Puts up a video camera watching a place: a wall around it (the first one hit every 15 degrees, farther than 200, not
// next to another camera), there the Neighbor's blueprint spawns the holder and the camera (ASosed::CreateHolderCamera,
// ASosed::CreateCamera); the camera is fed by the general generator and looks at the place
UCLASS()
class HELLONEIGHBORREBORN_API UBehSetCamera : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSetCamera();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	// Never used (the camera put up is a local of OnReturn)
	AVideoCamera* m_pCamera;   // 0x78
	// The place to watch
	FVector m_vLocation;   // 0x80
	// The wall point found and its normal
	FVector m_vPosition;   // 0x8C
	FVector m_vNormal;   // 0x98

};
