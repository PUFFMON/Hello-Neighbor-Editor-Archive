// TGameObjectIterator: the game's TObjectIterator (the lookups of the objects of a class: FindSosed, FindHuman, the
// Neighbor's choice of a TV, ...).
//
// TObjectIterator yields every object of the class in memory. In the game those are the game's own. In the editor they
// also are the objects of the editor's worlds: the preview worlds of its tools (Blueprint editors, Content Browser
// thumbnails), whose actors are initialized as in a game, levels loaded but not edited, and, while a level is played in
// the editor, the level being edited (the play world is a copy of it). The game's lookups leave those out in the
// editor, so that Play In Editor sees what the game sees (FindSosed found a thumbnail's Neighbor, and ASosed::BeginPlay
// failed its check). Built without the editor it is TObjectIterator.

#pragma once

#if WITH_EDITOR

// whether a level is being played in the editor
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
