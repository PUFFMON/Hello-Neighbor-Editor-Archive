// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Framework/JSON.h"
#include "Framework/Util.h"

FJSON::FJSON()
	: m_pJsonObject(nullptr)
{
}

FJSON::FJSON(FJsonObject* pJsonObject)
	: m_pJsonObject(pJsonObject)
{
}

FJSON::FJSON(const FJsonObject* pJsonObject)
	: m_pJsonObject(const_cast<FJsonObject*>(pJsonObject))
{
}

bool UJSONLibrary::GetValueAsString(const FJSON& JsonObject, const FString& FieldName, FString& StringValue)
{
	return JsonObject.m_pJsonObject && JsonObject.m_pJsonObject->TryGetStringField(FieldName, StringValue);
}

bool UJSONLibrary::GetValueAsInt(const FJSON& JsonObject, const FString& FieldName, int32& IntValue)
{
	return JsonObject.m_pJsonObject && JsonObject.m_pJsonObject->TryGetNumberField(FieldName, IntValue);
}

bool UJSONLibrary::GetValueAsFloat(const FJSON& JsonObject, const FString& FieldName, float& FloatValue)
{
	return JsonObject.m_pJsonObject && JSON::GetJsonValue(JsonObject.m_pJsonObject, FieldName, FloatValue);
}

bool UJSONLibrary::GetValueAsBool(const FJSON& JsonObject, const FString& FieldName, bool& BoolValue)
{
	return JsonObject.m_pJsonObject && JsonObject.m_pJsonObject->TryGetBoolField(FieldName, BoolValue);
}

bool UJSONLibrary::GetValueAsVector(const FJSON& JsonObject, const FString& FieldName, FVector& VectorValue)
{
	return JsonObject.m_pJsonObject && JSON::GetJsonValue(JsonObject.m_pJsonObject, FieldName, VectorValue);
}

bool UJSONLibrary::GetValueAsRotator(const FJSON& JsonObject, const FString& FieldName, FRotator& RotatorValue)
{
	return JsonObject.m_pJsonObject && JSON::GetJsonValue(JsonObject.m_pJsonObject, FieldName, RotatorValue);
}

void UJSONLibrary::SetValueAsString(FJSON JsonObject, const FString& FieldName, const FString& StringValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, StringValue);
	}
}

void UJSONLibrary::SetValueAsInt(FJSON JsonObject, const FString& FieldName, const int32 IntValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, IntValue);
	}
}

void UJSONLibrary::SetValueAsFloat(FJSON JsonObject, const FString& FieldName, const float FloatValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, FloatValue);
	}
}

void UJSONLibrary::SetValueAsBool(FJSON JsonObject, const FString& FieldName, const bool BoolValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, BoolValue);
	}
}

void UJSONLibrary::SetValueAsVector(FJSON JsonObject, const FString& FieldName, const FVector& VectorValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, VectorValue);
	}
}

void UJSONLibrary::SetValueAsRotator(FJSON JsonObject, const FString& FieldName, const FRotator& RotatorValue)
{
	if (JsonObject.m_pJsonObject)
	{
		JSON::SetJsonValue(JsonObject.m_pJsonObject, FieldName, RotatorValue);
	}
}

namespace JSON
{
	static const FJsonObject* GetObject(const FJsonObject* pJsonObject, const FString& FieldName)
	{
		const TSharedPtr<FJsonObject>* pObject = nullptr;
		return pJsonObject->TryGetObjectField(FieldName, pObject) && pObject ? pObject->Get() : nullptr;
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FString& StringValue)
	{
		return pJsonObject->TryGetStringField(FieldName, StringValue);
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, int32& IntValue)
	{
		return pJsonObject->TryGetNumberField(FieldName, IntValue);
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, uint32& UIntValue)
	{
		return pJsonObject->TryGetNumberField(FieldName, UIntValue);
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, float& FloatValue)
	{
		double d = 0.0;
		if (pJsonObject->TryGetNumberField(FieldName, d))
		{
			FloatValue = (float)d;
			return true;
		}
		return false;
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, bool& BoolValue)
	{
		return pJsonObject->TryGetBoolField(FieldName, BoolValue);
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FVector& VectorValue)
	{
		if (const FJsonObject* pObject = GetObject(pJsonObject, FieldName))
		{
			const bool b1 = GetJsonValue(pObject, TEXT("X"), VectorValue.X);
			const bool b2 = GetJsonValue(pObject, TEXT("Y"), VectorValue.Y);
			const bool b3 = GetJsonValue(pObject, TEXT("Z"), VectorValue.Z);
			return b1 && b2 && b3;
		}
		return false;
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FRotator& RotatorValue)
	{
		if (const FJsonObject* pObject = GetObject(pJsonObject, FieldName))
		{
			const bool b1 = GetJsonValue(pObject, TEXT("Pitch"), RotatorValue.Pitch);
			const bool b2 = GetJsonValue(pObject, TEXT("Yaw"), RotatorValue.Yaw);
			const bool b3 = GetJsonValue(pObject, TEXT("Roll"), RotatorValue.Roll);
			return b1 && b2 && b3;
		}
		return false;
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, UNeighborTask& NeighborTask)
	{
		if (const FJsonObject* pObject = GetObject(pJsonObject, FieldName))
		{
			int32 n = 0;
			const bool b1 = GetJsonValue(pObject, TEXT("ScanStruct"), NeighborTask.m_ScanStruct);
			const bool b2 = GetJsonValue(pObject, TEXT("Status"), n);
			NeighborTask.m_eStatus = (UNeighborTask::EStatus)n;
			const bool b3 = GetJsonValue(pObject, TEXT("ResetPatrul"), NeighborTask.m_bResetPatrul);
			return b1 && b2 && b3;
		}
		return false;
	}

	bool GetJsonValue(const FJsonObject* pJsonObject, const FString& FieldName, FScanResult& ScanResult)
	{
		if (const FJsonObject* pObject = GetObject(pJsonObject, FieldName))
		{
			int32 n = 0;
			const bool b1 = GetJsonValue(pObject, TEXT("Value"), ScanResult.m_fValue);
			const bool b2 = GetJsonValue(pObject, TEXT("Pos"), ScanResult.m_vPos);
			const bool b3 = GetJsonValue(pObject, TEXT("Type"), n);
			ScanResult.m_eType = (FScanResult::ETypeActor)n;
			const bool b4 = GetJsonValue(pObject, TEXT("VisiblePoint"), ScanResult.m_vVisiblePoint);
			bool b5 = true;
			FString srObject;
			if (GetJsonValue(pObject, TEXT("Object"), srObject))
			{
				ScanResult.m_pObject = FindActorByName<AFlatActor>(srObject);
				b5 = ScanResult.m_pObject != nullptr;
			}
			return b1 && b2 && b3 && b4 && b5;
		}
		return false;
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FString& StringValue)
	{
		pJsonObject->SetStringField(FieldName, StringValue);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const int32& IntValue)
	{
		pJsonObject->SetNumberField(FieldName, IntValue);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const uint32& UIntValue)
	{
		pJsonObject->SetNumberField(FieldName, UIntValue);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const float& FloatValue)
	{
		pJsonObject->SetNumberField(FieldName, FloatValue);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const bool& BoolValue)
	{
		pJsonObject->SetBoolField(FieldName, BoolValue);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FVector& VectorValue)
	{
		TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
		JsonObject->SetNumberField(TEXT("X"), VectorValue.X);
		JsonObject->SetNumberField(TEXT("Y"), VectorValue.Y);
		JsonObject->SetNumberField(TEXT("Z"), VectorValue.Z);
		pJsonObject->SetObjectField(FieldName, JsonObject);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FRotator& RotatorValue)
	{
		TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
		JsonObject->SetNumberField(TEXT("Pitch"), RotatorValue.Pitch);
		JsonObject->SetNumberField(TEXT("Yaw"), RotatorValue.Yaw);
		JsonObject->SetNumberField(TEXT("Roll"), RotatorValue.Roll);
		pJsonObject->SetObjectField(FieldName, JsonObject);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const UNeighborTask& NeighborTask)
	{
		TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
		SetJsonValue(JsonObject.Get(), TEXT("ScanStruct"), NeighborTask.m_ScanStruct);
		JsonObject->SetNumberField(TEXT("Status"), (int32)NeighborTask.m_eStatus);
		JsonObject->SetBoolField(TEXT("ResetPatrul"), NeighborTask.m_bResetPatrul);
		pJsonObject->SetObjectField(FieldName, JsonObject);
	}

	void SetJsonValue(FJsonObject* pJsonObject, const FString& FieldName, const FScanResult& ScanResult)
	{
		TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
		JsonObject->SetNumberField(TEXT("Value"), ScanResult.m_fValue);
		SetJsonValue(JsonObject.Get(), TEXT("Pos"), ScanResult.m_vPos);
		JsonObject->SetNumberField(TEXT("Type"), (int32)ScanResult.m_eType);
		SetJsonValue(JsonObject.Get(), TEXT("VisiblePoint"), ScanResult.m_vVisiblePoint);
		if (ScanResult.m_pObject)
		{
			JsonObject->SetStringField(TEXT("Object"), ScanResult.m_pObject->GetName());
		}
		pJsonObject->SetObjectField(FieldName, JsonObject);
	}
}
