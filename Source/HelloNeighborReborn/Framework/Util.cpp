// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Framework/Util.h"

bool RandBool()
{
	return FMath::Rand() % 2 == 0;
}

int32 RandInt(int32 max)
{
	return FMath::Rand() % max;
}

int32 RandInt(int32 min, int32 max)
{
	return min + FMath::Rand() % (max - min + 1);
}

float RandFloat(float max)
{
	return FMath::FRand() * max;
}

float RandFloat(float min, float max)
{
	return FMath::FRand() * (max - min) + min;
}

float RandSignf()
{
	return FMath::Rand() % 2 == 0 ? 1.0f : -1.0f;
}

FVector RandCircle(const FVector& center, float minRadius, float maxRadius)
{
	const float angle = RandFloat(2.0f * PI);
	const float radius = RandFloat(minRadius, maxRadius);
	return FVector(FMath::Cos(angle) * radius + center.X, FMath::Sin(angle) * radius + center.Y, center.Z);
}

FVector RandSphere(const FVector& center, float minRadius, float maxRadius)
{
	const float angle1 = RandFloat(2.0f * PI);
	const float angle2 = RandFloat(2.0f * PI);
	const float radius = RandFloat(minRadius, maxRadius);
	return FVector(FMath::Cos(angle1) * FMath::Sin(angle2), FMath::Sin(angle1) * FMath::Sin(angle2), FMath::Cos(angle2)) * radius + center;
}

FVector Vec2DToVec(const FVector2D& vector)
{
	return FVector(vector.X, vector.Y, 0.0f);
}

FVector VectorTo2D(const FVector& vector)
{
	return FVector(vector.X, vector.Y, 0.0f);
}

float RadToDeg(float a)
{
	return a * (180.0f / PI);
}

float DegToRad(float a)
{
	return a * (PI / 180.0f);
}

FVector2D ScreenGetSize()
{
	const FIntPoint Size = GEngine->GetGameUserSettings()->GetScreenResolution();
	return FVector2D(Size.X, Size.Y);
}

float ScreenGetSizeX()
{
	return ScreenGetSize().X;
}

float ScreenGetSizeY()
{
	return ScreenGetSize().Y;
}

FVector2D ScreenGetCenter()
{
	return ScreenGetSize() * 0.5f;
}

float ScreenGetCenterX()
{
	return ScreenGetSizeX() * 0.5f;
}

float ScreenGetCenterY()
{
	return ScreenGetSizeY() * 0.5f;
}

bool MathRectIsCross(const FVector2D& posite, const FVector2D& size, const FVector2D& point)
{
	return point.X > posite.X && point.X < posite.X + size.X && point.Y > posite.Y && point.Y < posite.Y + size.Y;
}

void MemDeleteObject(UObject* pObject)
{
	if (pObject && pObject->IsValidLowLevel() && !pObject->IsPendingKill())
	{
		pObject->ConditionalBeginDestroy();
	}
}

// How far to turn to get from angle1 to angle2.
float DiffAnglesDeg(float angle1, float angle2)
{
	float dif = FMath::Fmod(angle2 - angle1 + 180.0f, 360.0f) - 180.0f;
	if (dif > 180.0f)
	{
		dif -= 360.0f;
	}
	else if (dif < -180.0f)
	{
		dif += 360.0f;
	}
	return dif;
}

FRotator LerpRotators(const FRotator& src, const FRotator& tgr, float alpha)
{
	const FVector srcVec = src.Euler();
	const FVector tgrVec = tgr.Euler();
	FVector result;
	for (int32 i = 0; i < 3; ++i)
	{
		result[i] = srcVec[i] + DiffAnglesDeg(srcVec[i], tgrVec[i]) * alpha;
	}
	return FRotator::MakeFromEuler(result);
}
