// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Settings/RecoveryData.h"
#include "Framework/Util.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/FlatActor.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/AES.h"
#include "Misc/Base64.h"
#include "Misc/Crc.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

// Save file: JSON -> Base64 + "&" + checksum of the Base64 text -> padded with '$' to 16 bytes -> AES

static FString GetSaveFileName()
{
	return FPaths::GameSavedDir() / TEXT("tmp.hnb");
}

/** The save file key, put together from parts. */
static TArray<uint8> GetSaveKey()
{
	TArray<uint8> Key;
	Key.Append((const uint8*)"5GxUbEht", 8);
	Key.Append((const uint8*)"J8H2SO85", 8);
	Key.Append((const uint8*)"4E83pXhF", 8);
	Key.Append((const uint8*)"u9wX7WZ1", 8);
	Key.Add(0);
	return Key;
}

URecoveryData::URecoveryData()
{
	m_bLoadObjects = false;
}

void URecoveryData::Init(AHelloNeighborRebornGameMode* pGameMode)
{
	m_pGameMode = pGameMode;
}

void URecoveryData::SetLoadObjects(bool bResult)
{
	m_bLoadObjects = bResult;
}

void URecoveryData::DeleteSaveFile()
{
	FPlatformFileManager::Get().GetPlatformFile().DeleteFile(*GetSaveFileName());
}

void URecoveryData::Save(const FString& srLevel, FSaveParams Param)
{
	if (!m_pRoot.IsValid())
	{
		m_pRoot = MakeShareable(new FJsonObject);
	}
	TSharedPtr<FJsonObject> pMaps;
	if (m_pRoot->HasField(TEXT("Maps")))
	{
		pMaps = m_pRoot->GetObjectField(TEXT("Maps"));
	}
	else
	{
		pMaps = MakeShareable(new FJsonObject);
		m_pRoot->SetObjectField(TEXT("Maps"), pMaps);
	}
	if (pMaps->HasField(srLevel))
	{
		pMaps->RemoveField(srLevel);
	}
	TSharedPtr<FJsonObject> pMap = MakeShareable(new FJsonObject);
	pMaps->SetObjectField(srLevel, pMap);
	if (Param.SaveObjects)
	{
		TSharedPtr<FJsonObject> pObjects = MakeShareable(new FJsonObject);
		pMap->SetObjectField(TEXT("Objects"), pObjects);
		for (TObjectIterator<AFlatActor> it; it; ++it)
		{
			AFlatActor* pActor = *it;
			if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && pActor->IsNeedSave())
			{
				pActor->Pre_Save();
				TSharedPtr<FJsonObject> pObject = MakeShareable(new FJsonObject);
				pActor->Save(pObject.Get());
				pObjects->SetObjectField(pActor->GetName(), pObject);
			}
		}
	}
	if (Param.SaveNeighbor)
	{
		ASosed* pSosed = ASosed::FindSosed();
		if (pSosed)
		{
			TSharedPtr<FJsonObject> pNeighbor = MakeShareable(new FJsonObject);
			pMap->SetObjectField(TEXT("Neighbor"), pNeighbor);
			pSosed->Save(pNeighbor.Get());
		}
	}
	if (Param.SavePlayer)
	{
		AHuman* pHuman = AHuman::FindHuman();
		if (pHuman)
		{
			TSharedPtr<FJsonObject> pJsonHuman = MakeShareable(new FJsonObject);
			m_pRoot->SetObjectField(TEXT("Human"), pJsonHuman);
			pHuman->Save(pJsonHuman.Get(), pMap.Get());
		}
	}
	TSharedPtr<FJsonObject> pSettings = MakeShareable(new FJsonObject);
	pSettings->SetNumberField(TEXT("Language"), (double)m_pGameMode->GetLanguage());
	pSettings->SetBoolField(TEXT("InvertMouseY"), m_pGameMode->IsInvertMouseY());
	pSettings->SetNumberField(TEXT("SensivityMouse"), (double)m_pGameMode->GetSensivityMouse());
	m_pRoot->SetObjectField(TEXT("GameSettings"), pSettings);

	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&m_srJSON);
	FJsonSerializer::Serialize(m_pRoot.ToSharedRef(), Writer);

	const FString srFile = GetSaveFileName();
	FString srText = FBase64::Encode(m_srJSON);
	const int32 nChecksum = (int32)FCrc::Strihash_DEPRECATED(*srText);
	srText += TEXT('&');
	srText.AppendInt(nChecksum);
	const FTCHARToUTF8 Text(*srText);
	TArray<uint8> Data;
	Data.Append((const uint8*)Text.Get(), Text.Length());
	for (int32 nPad = 16 - (Data.Num() & 15); nPad > 0; --nPad)
	{
		Data.Add('$');
	}
	TArray<uint8> Key = GetSaveKey();
	FAES::EncryptData(Data.GetData(), Data.Num(), (ANSICHAR*)Key.GetData());
	FFileHelper::SaveArrayToFile(Data, *srFile);
}

void URecoveryData::Load(UWorld* pWorld)
{
	if (m_bLoadObjects)
	{
		return;
	}
	const FString srLevel = pWorld->GetName();
	TArray<uint8> Data;
	if (!FFileHelper::LoadFileToArray(Data, *GetSaveFileName()))
	{
		m_bLoadObjects = true;
		return;
	}
	TArray<uint8> Key = GetSaveKey();
	if (Data.Num() == 0 || (Data.Num() & 15) != 0)
	{
		m_bLoadObjects = true;
		return;
	}
	FAES::DecryptData(Data.GetData(), Data.Num(), (ANSICHAR*)Key.GetData());
	while (Data.Num() > 0 && Data.Last() == '$')
	{
		Data.Pop();
	}
	// the checksum is after the last '&'
	TArray<uint8> Checksum;
	while (Data.Num() > 0 && Data.Last() != '&')
	{
		Checksum.Insert(Data.Last(), 0);
		Data.Pop();
	}
	if (Data.Num() > 0)
	{
		Data.Pop();
	}
	FString srChecksum;
	FString srText;
	FFileHelper::BufferToString(srChecksum, Checksum.GetData(), Checksum.Num());
	FFileHelper::BufferToString(srText, Data.GetData(), Data.Num());
	if (FCrc::Strihash_DEPRECATED(*srText) != (uint32)FCString::Atoi64(*srChecksum))
	{
		m_bLoadObjects = true;
		return;
	}
	if (!FBase64::Decode(srText, m_srJSON))
	{
		m_bLoadObjects = true;
		return;
	}
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(m_srJSON);
	if (FJsonSerializer::Deserialize(Reader, m_pRoot))
	{
		const TSharedPtr<FJsonObject>* pMap = nullptr;
		const TSharedPtr<FJsonObject>* pMaps = nullptr;
		if (m_pRoot->TryGetObjectField(TEXT("Maps"), pMaps) && (*pMaps)->TryGetObjectField(srLevel, pMap) && pMap->IsValid())
		{
			const TSharedPtr<FJsonObject>* pObjects = nullptr;
			if ((*pMap)->TryGetObjectField(TEXT("Objects"), pObjects))
			{
				// what was destroyed before the save
				for (TObjectIterator<AFlatActor> it; it; ++it)
				{
					AFlatActor* pActor = *it;
					if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && !pActor->IsPendingKillPending())
					{
						const TSharedPtr<FJsonObject>* pObject = nullptr;
						if (!(*pObjects)->TryGetObjectField(pActor->GetName(), pObject) && pActor->IsNeedSave())
						{
							pActor->GetWorld()->DestroyActor(pActor, false, true);
						}
					}
				}
				TArray<FString> NotFound;
				for (const auto& Pair : (*pObjects)->Values)
				{
					TSharedPtr<FJsonObject> pObject = (*pObjects)->GetObjectField(Pair.Key);
					if (!pObject.IsValid())
					{
						continue;
					}
					AFlatActor* pActor = FindActorByName<AFlatActor>(Pair.Key);
					if (!pActor)
					{
						NotFound.Add(Pair.Key);
					}
					else if (pActor->IsNeedSave())
					{
						pActor->Load(pObject.Get());
					}
				}
				// what was spawned before the save
				for (const FString& srName : NotFound)
				{
					TSharedPtr<FJsonObject> pObject = (*pObjects)->GetObjectField(srName);
					if (!pObject.IsValid())
					{
						continue;
					}
					const FString srClass = pObject->GetStringField(TEXT("ClassGeneratedBy"));
					if (srClass.IsEmpty())
					{
						continue;
					}
					UClass* pClass = LoadObject<UClass>(nullptr, *srClass);
					if (pClass)
					{
						FActorSpawnParameters SpawnParams;
						AFlatActor* pActor = Cast<AFlatActor>(pWorld->SpawnActor(pClass, nullptr, nullptr, SpawnParams));
						if (pActor)
						{
							pActor->Load(pObject.Get());
						}
					}
				}
			}
			TSharedPtr<FJsonObject> pNeighbor = (*pMap)->GetObjectField(TEXT("Neighbor"));
			if (pNeighbor.IsValid())
			{
				ASosed* pSosed = ASosed::FindSosed();
				if (pSosed)
				{
					pSosed->Load(pNeighbor.Get());
				}
			}
		}
		if (m_pRoot->HasField(TEXT("Human")))
		{
			TSharedPtr<FJsonObject> pJsonHuman = m_pRoot->GetObjectField(TEXT("Human"));
			if (pJsonHuman.IsValid())
			{
				AHuman* pHuman = AHuman::FindHuman();
				if (pHuman)
				{
					pHuman->Load(pJsonHuman.Get(), pMap);
				}
			}
		}
		const TSharedPtr<FJsonObject>* pSettings = nullptr;
		if (m_pRoot->TryGetObjectField(TEXT("GameSettings"), pSettings))
		{
			int32 nLanguage = 0;
			(*pSettings)->TryGetNumberField(TEXT("Language"), nLanguage);
			m_pGameMode->SetLanguage((ELanguage)nLanguage);
			bool bInvert = false;
			(*pSettings)->TryGetBoolField(TEXT("InvertMouseY"), bInvert);
			m_pGameMode->InvertMouseY(bInvert);
			double fSensivity = 1.0;
			(*pSettings)->TryGetNumberField(TEXT("SensivityMouse"), fSensivity);
			m_pGameMode->SetSensivityMouse((float)fSensivity);
		}
	}
	m_bLoadObjects = true;
}

/** Also called by the game mode, right after Load. */
void URecoveryData::PostLoad()
{
	Super::PostLoad();
	for (TObjectIterator<AFlatActor> it; it; ++it)
	{
		AFlatActor* pActor = *it;
		if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && !pActor->IsPendingKillPending() && !pActor->IsPendingKill() && pActor->IsNeedSave())
		{
			pActor->LoadPost();
		}
	}
	AHuman* pHuman = AHuman::FindHuman();
	if (pHuman)
	{
		pHuman->LoadPost();
	}
}
