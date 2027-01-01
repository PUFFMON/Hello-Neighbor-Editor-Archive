#pragma once

#if WITH_EDITOR

inline bool IsPlayingInEditor()
{
	if (GEngine)
	{
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			if (Context.WorldType == EWorldType::PIE && Context.World())
			{
				return true;
			}
		}
	}
	return false;
}

template<class T>
class TGameObjectIterator : public TObjectIterator<T>
{
public:
	TGameObjectIterator()
		: bPlaying(IsPlayingInEditor())
	{
		SkipEditorObjects();
	}

	void operator++()
	{
		TObjectIterator<T>::operator++();
		SkipEditorObjects();
	}

private:
	void SkipEditorObjects()
	{
		while (*this && IsEditorObject(this->GetObject()))
		{
			this->Advance();
		}
	}

	bool IsEditorObject(const UObject* Object) const
	{
		if (!IsValid(Object) || Object->HasAnyFlags(RF_ClassDefaultObject | RF_ArchetypeObject)) return true;
		const UWorld* World = Object->GetWorld();
		if (!World)
		{
			return false;
		}
		return World->WorldType == EWorldType::Preview || World->WorldType == EWorldType::Inactive || (bPlaying && !World->IsGameWorld());
	}

	bool bPlaying;
};

#else

template<class T>
using TGameObjectIterator = TObjectIterator<T>;

#endif
