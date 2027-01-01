// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "JSON.generated.h"

USTRUCT()
struct FJSON
{
	GENERATED_USTRUCT_BODY()

	FJsonObject* m_pJsonObject;

	FJSON(const FJsonObject* pJsonObject);
	FJSON(FJsonObject* pJsonObject);
	FJSON();
};

UCLASS()
class HELLONEIGHBORREBORN_API UJSONLibrary : public UObject
{
	GENERATED_BODY()

public:
	UJSONLibrary(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
	{
	}

	// load
	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as String"))
	static bool GetValueAsString(const FJSON& JsonObject, const FString& FieldName, FString& StringValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as Int"))
	static bool GetValueAsInt(const FJSON& JsonObject, const FString& FieldName, int32& IntValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as Float"))
	static bool GetValueAsFloat(const FJSON& JsonObject, const FString& FieldName, float& FloatValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as Bool"))
	static bool GetValueAsBool(const FJSON& JsonObject, const FString& FieldName, bool& BoolValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as Vector"))
	static bool GetValueAsVector(const FJSON& JsonObject, const FString& FieldName, FVector& VectorValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "GetValue as Rotator"))
	static bool GetValueAsRotator(const FJSON& JsonObject, const FString& FieldName, FRotator& RotatorValue);

	// save
	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as String"))
	static void SetValueAsString(FJSON JsonObject, const FString& FieldName, const FString& StringValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as Int"))
	static void SetValueAsInt(FJSON JsonObject, const FString& FieldName, const int32 IntValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as Float"))
	static void SetValueAsFloat(FJSON JsonObject, const FString& FieldName, const float FloatValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as Bool"))
	static void SetValueAsBool(FJSON JsonObject, const FString& FieldName, const bool BoolValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as Vector"))
	static void SetValueAsVector(FJSON JsonObject, const FString& FieldName, const FVector& VectorValue);

	UFUNCTION(BlueprintCallable, Category = "JSON", meta = (DisplayName = "SetValue as Rotator"))
	static void SetValueAsRotator(FJSON JsonObject, const FString& FieldName, const FRotator& RotatorValue);
};
