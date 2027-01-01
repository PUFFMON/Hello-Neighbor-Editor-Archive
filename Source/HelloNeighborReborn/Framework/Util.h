// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Framework/JSON.h"
#include "Gameplay/FlatStatics.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/LogicVolume.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

bool RandBool();
int32 RandInt(int32 max);
int32 RandInt(int32 min, int32 max);
float RandFloat(float max);
float RandFloat(float min, float max);
float RandSignf();
FVector RandCircle(const FVector& center, float minRadius, float maxRadius);
FVector RandSphere(const FVector& center, float minRadius, float maxRadius);
FVector Vec2DToVec(const FVector2D& vector);
FVector VectorTo2D(const FVector& vector);
float RadToDeg(float a);
float DegToRad(float a);
FVector2D ScreenGetSize();
float ScreenGetSizeX();
float ScreenGetSizeY();
FVector2D ScreenGetCenter();
float ScreenGetCenterX();
float ScreenGetCenterY();
bool MathRectIsCross(const FVector2D& posite, const FVector2D& size, const FVector2D& point);
void MemDeleteObject(UObject* pObject);
float DiffAnglesDeg(float angle1, float angle2);
FRotator LerpRotators(const FRotator& src, const FRotator& tgr, float alpha);

namespace JSON
{
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FString& StringValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, int32& IntValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, uint32& UIntValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, float& FloatValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, bool& BoolValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FVector& VectorValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FRotator& RotatorValue);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, UNeighborTask& NeighborTask);
	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FScanResult& ScanResult);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FString& StringValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const int32& IntValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const uint32& UIntValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const float& FloatValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const bool& BoolValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FVector& VectorValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FRotator& RotatorValue);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const UNeighborTask& NeighborTask);
	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FScanResult& ScanResult);
}

template<class T>
T* FindActorByName(const FString& srName)
{
	for (TObjectIterator<T> it; it; ++it)
	{
		T* pActor = *it;
		if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && !pActor->IsPendingKillPending() && pActor->GetName() == srName)
		{
			return pActor;
		}
	}
	return nullptr;
}

/** Nearest usable object of a class, by walking distance. "tags" may name actor tags the object must have one of. */
template<class T>
T* FindNearObject(const FString& tags, const FVector& location, const TArray<T*>* pIgnoreds)
{
	T* pBestActor = nullptr;
	float bestDistance = 0.0f;
	TArray<FString> tagsArr;
	if (tags.Len() > 0)
	{
		tagsArr.Add(tags);
	}
	for (TObjectIterator<T> it; it; ++it)
	{
		T* pActor = *it;
		if (!pActor->IsActorInitialized() || !UFlatStatics::IsObjectAvailable(pActor))
		{
			continue;
		}
		bool checkTags = tagsArr.Num() == 0;
		for (int32 i = 0; i < tagsArr.Num() && !checkTags; ++i)
		{
			checkTags = pActor->ActorHasTag(*tagsArr[i]);
		}
		if (!checkTags || (pIgnoreds && pIgnoreds->Contains(pActor)))
		{
			continue;
		}
		const float tempDistance = UFlatStatics::CalcPathDistance(location, pActor->GetActorLocation());
		if (!pBestActor || tempDistance < bestDistance)
		{
			pBestActor = pActor;
			bestDistance = tempDistance;
		}
	}
	return pBestActor;
}

template<class T>
T* FindNearObject(const FString& tags, const FVector& location, T* pIgnore = nullptr)
{
	TArray<T*> ignoreds;
	if (pIgnore)
	{
		ignoreds.Add(pIgnore);
	}
	return FindNearObject<T>(tags, location, &ignoreds);
}

/** Starts a behavior on top of the neighbor's behavior stack. */
template<class T>
T* CreateBehavior(UBehavior* pLaunchedBehavior)
{
	T* pNew = NewObject<T>(GetTransientPackage());
	((UBehavior*)pNew)->Init(pLaunchedBehavior);
	ASosed::FindSosed()->PushBehavior(pNew);
	return pNew;
}

/** Starts a behavior on top of pBeforeBehavior, ending everything that ran above it. */
template<class T>
T* InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pLaunchedBehavior)
{
	T* pNew = NewObject<T>(GetTransientPackage());
	((UBehavior*)pNew)->Init(pLaunchedBehavior);
	ASosed* pSosed = ASosed::FindSosed();
	pSosed->DestroyBehaviorTo(pBeforeBehavior);
	pSosed->InsertBehavior(pBeforeBehavior, pNew);
	return pNew;
}
