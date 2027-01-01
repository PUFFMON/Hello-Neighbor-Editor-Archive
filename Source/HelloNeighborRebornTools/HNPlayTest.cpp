// Not part of the original game. HNImport -mode=play: plays a map the way Play In Editor does, headless: the map is
// loaded as the edited world, each session gets a PIE copy of it, the project's game instance, a local player and a game
// viewport client (without a window), the steps of UGameInstance::StartPIEGameInstance, then frames of the play world's
// tick and the editor's end of play. Before play begins, the play level's actors are listed in the order they begin play,
// with what each is (net actor or not, initialized, Neighbor lookups in its class). Thumbnail-like previews of classes
// (-previews=) can be spawned first, as the Content Browser does for Blueprint thumbnails.
//
//   -mode=play -map=/Game/Maps/Level_1 [-frames=150] [-sessions=2] [-previews=/Game/Sosed/BP_Sosed.BP_Sosed_C,...] [-nav] [-windows] [-spot]

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "Editor.h"
#include "PreviewScene.h"
#include "GameMapsSettings.h"
#include "GameFramework/GameMode.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameViewportClient.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavigationPath.h"
#include "AI/Navigation/RecastNavMesh.h"
#include "AI/NavigationOctree.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/ModelComponent.h"
#include "PhysicsEngine/BodySetup.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNPlay, Log, All);

namespace
{
	// as ULevel::SortActorList decides it (ULevel::IsNetActor)
	bool IsNetActorForPlay(const AActor* Actor)
	{
		const ENetRole NetRole = (Actor->GetNetMode() < NM_Client) ? Actor->GetRemoteRole() : (ENetRole)Actor->Role;
		return NetRole > ROLE_None;
	}

	const TCHAR* WorldTypeName(const UWorld* World)
	{
		if (!World)
		{
			return TEXT("no world");
		}
		switch (World->WorldType)
		{
		case EWorldType::Game: return TEXT("Game");
		case EWorldType::Editor: return TEXT("Editor");
		case EWorldType::PIE: return TEXT("PIE");
		case EWorldType::Preview: return TEXT("Preview");
		case EWorldType::Inactive: return TEXT("Inactive");
		default: return TEXT("None");
		}
	}

	// whether a Blueprint class's bytecode calls the function (the script holds the function's address)
	bool ScriptCalls(UClass* Class, UFunction* Function)
	{
		if (!Function)
		{
			return false;
		}
		const UPTRINT Address = (UPTRINT)Function;
		for (UClass* C = Class; C && C->ClassGeneratedBy; C = C->GetSuperClass())
		{
			for (TFieldIterator<UFunction> It(C, EFieldIteratorFlags::ExcludeSuper); It; ++It)
			{
				const TArray<uint8>& Script = It->Script;
				for (int32 i = 0; i + (int32)sizeof(UPTRINT) <= Script.Num(); i++)
				{
					if (FMemory::Memcmp(&Script[i], &Address, sizeof(UPTRINT)) == 0)
					{
						return true;
					}
				}
			}
		}
		return false;
	}

	// the navigation mesh's tiles and polygons
	FString NavMeshStats(UWorld* World)
	{
		UNavigationSystem* NavSys = World->GetNavigationSystem();
		ARecastNavMesh* Nav = NavSys ? Cast<ARecastNavMesh>(NavSys->GetMainNavData(FNavigationSystem::DontCreate)) : nullptr;
		if (!Nav)
		{
			return TEXT("no navigation mesh");
		}
		const int32 TileSlots = Nav->GetNavMeshTilesCount();
		int32 Tiles = 0, Polys = 0;
		TArray<FNavPoly> TilePolys;
		for (int32 i = 0; i < TileSlots; i++)
		{
			TilePolys.Reset();
			if (Nav->GetPolysInTile(i, TilePolys) && TilePolys.Num() > 0)
			{
				Tiles++;
				Polys += TilePolys.Num();
			}
		}
		return FString::Printf(TEXT("%s: %d tiles with polygons (of %d), %d polygons, building %d"), *Nav->GetName(), Tiles, TileSlots, Polys, (int32)NavSys->IsNavigationBuildInProgress());
	}

	// the navigation mesh's generation settings, and its polygon count per tile (with a polygon's location)
	FString NavMeshSettings(UWorld* World)
	{
		UNavigationSystem* NavSys = World->GetNavigationSystem();
		ARecastNavMesh* N = NavSys ? Cast<ARecastNavMesh>(NavSys->GetMainNavData(FNavigationSystem::DontCreate)) : nullptr;
		if (!N)
		{
			return TEXT("no navigation mesh");
		}
		return FString::Printf(TEXT("%s (%s): tile %.0f, cell %.1f/%.1f, agent radius %.1f height %.1f max height %.1f slope %.1f step %.1f, min region %.0f, merge %.0f, simplification %.2f, partitioning %d/%d, low height %d, voxel filtering %d, runtime generation %d"),
			*N->GetName(), *N->GetClass()->GetName(), N->TileSizeUU, N->CellSize, N->CellHeight, N->AgentRadius, N->AgentHeight, N->AgentMaxHeight, N->AgentMaxSlope,
			N->AgentMaxStepHeight, N->MinRegionArea, N->MergeRegionSize, N->MaxSimplificationError, (int32)N->RegionPartitioning, (int32)N->LayerPartitioning,
			(int32)N->bMarkLowHeightAreas, (int32)N->bPerformVoxelFiltering, (int32)N->GetRuntimeGenerationMode());
	}

	// polygons per tile, by the tile's grid place (x, y, layer: tile slots get reused when tiles are rebuilt)
	TMap<int32, TPair<int32, FVector>> NavMeshTiles(UWorld* World)
	{
		TMap<int32, TPair<int32, FVector>> Tiles;
		UNavigationSystem* NavSys = World->GetNavigationSystem();
		ARecastNavMesh* N = NavSys ? Cast<ARecastNavMesh>(NavSys->GetMainNavData(FNavigationSystem::DontCreate)) : nullptr;
		TArray<FNavPoly> Polys;
		for (int32 i = 0; N && i < N->GetNavMeshTilesCount(); i++)
		{
			Polys.Reset();
			int32 X = 0, Y = 0, Layer = 0;
			if (N->GetPolysInTile(i, Polys) && Polys.Num() > 0 && N->GetNavMeshTileXY(i, X, Y, Layer))
			{
				const int32 Key = ((X + 512) << 20) | ((Y + 512) << 8) | (Layer & 0xFF);
				TPair<int32, FVector>* T = Tiles.Find(Key);
				if (!T)
				{
					T = &Tiles.Add(Key, TPairInitializer<int32, FVector>(0, Polys[0].Center));
				}
				T->Key += Polys.Num();
			}
		}
		return Tiles;
	}

	// what the Neighbor does: where, how fast, moving how, following a path or not
	FString SosedState(UWorld* World)
	{
		for (TActorIterator<ACharacter> It(World); It; ++It)
		{
			if (!It->GetClass()->GetName().Contains(TEXT("Sosed")))
			{
				continue;
			}
			ACharacter* C = *It;
			AAIController* AI = Cast<AAIController>(C->GetController());
			UPathFollowingComponent* PF = AI ? AI->GetPathFollowingComponent() : nullptr;
			const TCHAR* Status = TEXT("-");
			if (PF)
			{
				switch (PF->GetStatus())
				{
				case EPathFollowingStatus::Idle: Status = TEXT("idle"); break;
				case EPathFollowingStatus::Waiting: Status = TEXT("waiting"); break;
				case EPathFollowingStatus::Paused: Status = TEXT("paused"); break;
				case EPathFollowingStatus::Moving: Status = TEXT("moving"); break;
				}
			}
			const FNavPathSharedPtr Path = PF ? PF->GetPath() : FNavPathSharedPtr();
			return FString::Printf(TEXT("%s at %s, speed %.0f (max %.0f), mode %d, path %s (%d points%s), goal %s"), *C->GetName(), *C->GetActorLocation().ToCompactString(),
				C->GetVelocity().Size(), C->GetCharacterMovement()->GetMaxSpeed(), (int32)C->GetCharacterMovement()->MovementMode, Status,
				Path.IsValid() ? Path->GetPathPoints().Num() : 0, Path.IsValid() && Path->IsPartial() ? TEXT(", partial") : TEXT(""),
				Path.IsValid() && Path->GetPathPoints().Num() > 0 ? *Path->GetPathPoints().Last().Location.ToCompactString() : TEXT("-"));
		}
		return TEXT("no Neighbor");
	}

	// the BSP's collision, a trace down at the Neighbor, and paths from him to the level's control points and doors
	void NavigationReport(UWorld* World)
	{
		int32 Valid = 0, Total = 0;
		for (UModelComponent* MC : World->PersistentLevel->ModelComponents)
		{
			if (MC)
			{
				Total++;
				Valid += MC->GetBodyInstance() && MC->GetBodyInstance()->IsValidBodyInstance() ? 1 : 0;
			}
		}
		UE_LOG(LogHNPlay, Display, TEXT("BSP: %d of %d model components with collision"), Valid, Total);
		// the BSP in the navigation octree: elements, their exported geometry
		{
			UNavigationSystem* NS = World->GetNavigationSystem();
			const FNavigationOctree* Octree = NS ? NS->GetNavOctree() : nullptr;
			int32 InOctree = 0, WithGeometry = 0, Pending = 0, Bytes = 0;
			for (UModelComponent* MC : World->PersistentLevel->ModelComponents)
			{
				const FOctreeElementId* Id = MC && NS ? NS->GetObjectsNavOctreeId(MC) : nullptr;
				if (!Id || !Octree || !Id->IsValidId())
				{
					continue;
				}
				InOctree++;
				const FNavigationOctreeElement& E = Octree->GetElementById(*Id);
				WithGeometry += E.Data->HasGeometry() ? 1 : 0;
				Pending += E.Data->IsPendingLazyGeometryGathering() ? 1 : 0;
				Bytes += E.Data->CollisionData.Num();
			}
			UE_LOG(LogHNPlay, Display, TEXT("BSP in the navigation octree: %d of %d components, %d with geometry (%d bytes), %d pending"), InOctree, Total, WithGeometry, Bytes, Pending);
		}
		ACharacter* Sosed = nullptr;
		for (TActorIterator<ACharacter> It(World); It; ++It)
		{
			Sosed = It->GetClass()->GetName().Contains(TEXT("Sosed")) ? *It : Sosed;
		}
		if (!Sosed)
		{
			return;
		}
		FHitResult Hit;
		const FVector At = Sosed->GetActorLocation();
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(Sosed);
		if (World->LineTraceSingleByChannel(Hit, At, At - FVector(0, 0, 1000), ECC_WorldStatic, Params))
		{
			UE_LOG(LogHNPlay, Display, TEXT("Under the Neighbor: %s (%s) at %.0f"), Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("-"), Hit.Component.IsValid() ? *Hit.Component->GetName() : TEXT("-"), Hit.ImpactPoint.Z);
		}
		else
		{
			UE_LOG(LogHNPlay, Display, TEXT("Under the Neighbor: nothing"));
		}
		UNavigationSystem* NavSys = World->GetNavigationSystem();
		int32 Ok = 0, Partial = 0, Failed = 0;
		for (TActorIterator<AActor> It(World); It; ++It)
		{
			const FString ClassName = It->GetClass()->GetName();
			if (!ClassName.Contains(TEXT("ControlPoint")) && !ClassName.StartsWith(TEXT("BP_Door")))
			{
				continue;
			}
			UNavigationPath* Path = NavSys ? NavSys->FindPathToLocationSynchronously(World, At, It->GetActorLocation(), Sosed) : nullptr;
			const bool bValid = Path && Path->IsValid();
			const bool bPartial = bValid && Path->IsPartial();
			Ok += bValid && !bPartial ? 1 : 0;
			Partial += bPartial ? 1 : 0;
			Failed += bValid ? 0 : 1;
			UE_LOG(LogHNPlay, Display, TEXT("  path to %s %s: %s, %d points, length %.0f"), *It->GetName(), *It->GetActorLocation().ToCompactString(),
				!bValid ? TEXT("FAILED") : bPartial ? TEXT("partial") : TEXT("ok"), bValid ? Path->PathPoints.Num() : 0, bValid ? Path->GetPathLength() : 0.0f);
		}
		UE_LOG(LogHNPlay, Display, TEXT("Paths from the Neighbor: %d ok, %d partial, %d failed"), Ok, Partial, Failed);
	}

	// (-windows) what a thrown object does to a window: the OnHit a blocking hit of its glass reaches (the delegate
	// AFlatActor binds to OnComponentHit), for one unbroken glass part of each window in turn. Returns the parts hit.
	int32 HitWindowGlass(UWorld* World, int32 WindowIndex)
	{
		UClass* WindowClass = FindObject<UClass>(ANY_PACKAGE, TEXT("Window"));
		UClass* FlatActorClass = FindObject<UClass>(ANY_PACKAGE, TEXT("FlatActor"));
		if (!WindowClass || !FlatActorClass)
		{
			return 0;
		}
		// something to throw: any object of the game that is not a window
		AActor* Thrown = nullptr;
		for (TActorIterator<AActor> It(World); It && !Thrown; ++It)
		{
			Thrown = It->IsA(FlatActorClass) && !It->IsA(WindowClass) ? *It : nullptr;
		}
		int32 Index = 0;
		for (TActorIterator<AActor> It(World, WindowClass); It; ++It, ++Index)
		{
			if (Index != WindowIndex)
			{
				continue;
			}
			UFunction* OnHit = It->FindFunction(TEXT("OnHit"));
			if (!OnHit || !Thrown)
			{
				UE_LOG(LogHNPlay, Error, TEXT("No OnHit on %s, or nothing to throw"), *It->GetName());
				return 0;
			}
			UE_LOG(LogHNPlay, Display, TEXT("Throwing %s at %s"), *Thrown->GetName(), *It->GetName());
			int32 Hits = 0;
			TInlineComponentArray<UStaticMeshComponent*> Meshes;
			It->GetComponents(Meshes);
			for (UStaticMeshComponent* Glass : Meshes)
			{
				if (!Glass->GetName().StartsWith(TEXT("GlassMeshComponent")) || !Glass->StaticMesh)
				{
					continue;
				}
				TArray<uint8> Parms;
				Parms.AddZeroed(OnHit->ParmsSize);
				for (TFieldIterator<UProperty> P(OnHit); P && (P->PropertyFlags & CPF_Parm); ++P)
				{
					P->InitializeValue_InContainer(Parms.GetData());
					void* Value = P->ContainerPtrToValuePtr<void>(Parms.GetData());
					if (UObjectPropertyBase* O = Cast<UObjectPropertyBase>(*P))
					{
						UObject* Object = O->PropertyClass->IsChildOf(UPrimitiveComponent::StaticClass())
							? (O->GetName().Contains(TEXT("Other")) ? (UObject*)Thrown->GetRootComponent() : (UObject*)Glass)
							: (UObject*)(O->GetName().Contains(TEXT("Self")) ? (AActor*)*It : Thrown);
						O->SetObjectPropertyValue(Value, Object);
					}
					else if (UStructProperty* S = Cast<UStructProperty>(*P))
					{
						if (S->Struct->GetFName() == NAME_Vector)
						{
							*(FVector*)Value = FVector(5000.0f, 0.0f, 0.0f);
						}
					}
				}
				It->ProcessEvent(OnHit, Parms.GetData());
				for (TFieldIterator<UProperty> P(OnHit); P && (P->PropertyFlags & CPF_Parm); ++P)
				{
					P->DestroyValue_InContainer(Parms.GetData());
				}
				Hits++;
			}
			return Hits;
		}
		return -1;
	}

	// (-collision) the simple collision the physics engine could not cook, by owner
	void CollisionReport(UWorld* World)
	{
		int32 Total = 0, Failed = 0;
		TMap<FString, int32> FailedBy;
		for (TActorIterator<AActor> It(World); It; ++It)
		{
			TInlineComponentArray<UPrimitiveComponent*> Primitives;
			It->GetComponents(Primitives);
			for (UPrimitiveComponent* P : Primitives)
			{
				UBodySetup* Setup = P->GetBodySetup();
				if (!Setup)
				{
					continue;
				}
				Setup->CreatePhysicsMeshes();
				for (const FKConvexElem& E : Setup->AggGeom.ConvexElems)
				{
					Total++;
					if (!E.ConvexMesh)
					{
						Failed++;
						const FString Key = FString::Printf(TEXT("%s (%s) %s, %d vertices, box %s"), *It->GetName(), *It->GetClass()->GetName(), *Setup->GetPathName(), E.VertexData.Num(), *E.ElemBox.GetSize().ToCompactString());
						FailedBy.FindOrAdd(Key)++;
					}
				}
			}
		}
		UE_LOG(LogHNPlay, Display, TEXT("Collision: %d convex shapes, %d did not cook"), Total, Failed);
		for (const TPair<FString, int32>& F : FailedBy)
		{
			UE_LOG(LogHNPlay, Display, TEXT("  x%d %s"), F.Value, *F.Key);
		}
	}

	void ListSosedObjects(const TCHAR* When)
	{
		UClass* SosedClass = FindObject<UClass>(ANY_PACKAGE, TEXT("Sosed"));
		if (!SosedClass)
		{
			return;
		}
		TArray<UObject*> Objects;
		GetObjectsOfClass(SosedClass, Objects, true, RF_ClassDefaultObject);
		UE_LOG(LogHNPlay, Display, TEXT("Neighbors in memory %s: %d"), When, Objects.Num());
		for (UObject* O : Objects)
		{
			AActor* A = Cast<AActor>(O);
			UE_LOG(LogHNPlay, Display, TEXT("  %s  world %s (%s)  initialized %d  begun play %d"), *O->GetPathName(), A && A->GetWorld() ? *A->GetWorld()->GetPathName() : TEXT("-"),
				WorldTypeName(A ? A->GetWorld() : nullptr), A ? (int32)A->IsActorInitialized() : -1, A ? (int32)A->HasActorBegunPlay() : -1);
		}
	}
}

int32 UHNImportCommandlet::PlayMap(const FString& MapName, int32 Frames, int32 Sessions, const TArray<FString>& PreviewClasses)
{
	// the modules the editor has loaded and a commandlet has not (game sessions and logins go through them)
	FModuleManager::Get().LoadModule(TEXT("OnlineSubsystem"));
	FModuleManager::Get().LoadModule(TEXT("OnlineSubsystemUtils"));

	// the map as the editor opens it (UEditorEngine::Map_Load)
	const FName PackageFName(*MapName);
	UWorld::WorldTypePreLoadMap.FindOrAdd(PackageFName) = EWorldType::Editor;
	UPackage* Package = LoadPackage(nullptr, *MapName, LOAD_None);
	UWorld::WorldTypePreLoadMap.Remove(PackageFName);
	UWorld* World = Package ? UWorld::FindWorldInPackage(Package) : nullptr;
	if (!World)
	{
		UE_LOG(LogHNPlay, Error, TEXT("Cannot load the map %s"), *MapName);
		Errors++;
		return 0;
	}
	FWorldContext& EditorContext = GEditor->GetEditorWorldContext();
	EditorContext.SetCurrentWorld(World);
	GWorld = World;
	World->WorldType = EWorldType::Editor;
	if (!World->bIsWorldInitialized)
	{
		World->InitWorld(UWorld::InitializationValues().ShouldSimulatePhysics(false).EnableTraceCollision(true));
	}
	World->AddToRoot();
	World->UpdateWorldComponents(true, true);
	World->FlushLevelStreaming();
	UE_LOG(LogHNPlay, Display, TEXT("Loaded %s: %d actors, %d streaming levels"), *MapName, World->PersistentLevel->Actors.Num(), World->StreamingLevels.Num());

	// previews of classes, initialized as in the Content Browser's thumbnail scenes
	TArray<FPreviewScene*> Previews;
	for (const FString& ClassName : PreviewClasses)
	{
		UClass* Class = LoadObject<UClass>(nullptr, *ClassName);
		if (!Class || !Class->IsChildOf(AActor::StaticClass()))
		{
			UE_LOG(LogHNPlay, Error, TEXT("No actor class %s"), *ClassName);
			Errors++;
			continue;
		}
		FPreviewScene* Scene = new FPreviewScene(FPreviewScene::ConstructionValues());
		FActorSpawnParameters SpawnInfo;
		SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnInfo.bNoFail = true;
		SpawnInfo.ObjectFlags = RF_Transient;
		AActor* Actor = Scene->GetWorld()->SpawnActor<AActor>(Class, SpawnInfo);
		UE_LOG(LogHNPlay, Display, TEXT("Preview of %s: %s (initialized %d)"), *ClassName, Actor ? *Actor->GetPathName() : TEXT("not spawned"), Actor ? (int32)Actor->IsActorInitialized() : 0);
		Previews.Add(Scene);
	}

	UClass* SosedClass = FindObject<UClass>(ANY_PACKAGE, TEXT("Sosed"));
	UFunction* FindSosed = SosedClass ? SosedClass->FindFunctionByName(TEXT("FindSosed")) : nullptr;
	const TCHAR* NativeLookups[] = { TEXT("FlatActor"), TEXT("Door"), TEXT("Window"), TEXT("Banana"), TEXT("Mantrap"), TEXT("Music"), TEXT("Scenario"), TEXT("Human") };
	TArray<UClass*> LookupClasses;
	for (const TCHAR* Name : NativeLookups)
	{
		if (UClass* C = FindObject<UClass>(ANY_PACKAGE, Name))
		{
			LookupClasses.Add(C);
		}
	}
	UClass* FlatComponentClass = FindObject<UClass>(ANY_PACKAGE, TEXT("FlatComponent"));

	for (int32 Session = 1; Session <= Sessions; Session++)
	{
		UE_LOG(LogHNPlay, Display, TEXT("==== Session %d"), Session);
		ListSosedObjects(TEXT("before the session"));

		// UEditorEngine::PlayInEditor and CreatePIEGameInstance
		GEditor->EditorWorld = World;
		FStringClassReference GameInstanceClassName = GetDefault<UGameMapsSettings>()->GameInstanceClass;
		UClass* GameInstanceClass = GameInstanceClassName.IsValid() ? LoadObject<UClass>(nullptr, *GameInstanceClassName.ToString()) : UGameInstance::StaticClass();
		if (!GameInstanceClass)
		{
			GameInstanceClass = UGameInstance::StaticClass();
		}
		UGameInstance* GameInstance = NewObject<UGameInstance>(GEditor, GameInstanceClass);
		GameInstance->AddToRoot();
		if (!GameInstance->InitializePIE(false, 0, false))
		{
			UE_LOG(LogHNPlay, Error, TEXT("The PIE world could not be made"));
			Errors++;
			return 0;
		}
		FWorldContext* PieContext = GameInstance->GetWorldContext();
		UWorld* PlayWorld = PieContext->World();
		GEditor->PlayWorld = PlayWorld;
		SetPlayInEditorWorld(PlayWorld);
		UE_LOG(LogHNPlay, Display, TEXT("PIE world %s"), *PlayWorld->GetPathName());
		// the local player (without the game viewport client, which needs Slate)
		FString Error;
		ULocalPlayer* Player = GameInstance->CreateLocalPlayer(0, Error, false);
		if (!Player)
		{
			UE_LOG(LogHNPlay, Error, TEXT("No local player: %s"), *Error);
			Errors++;
			return 0;
		}

		// UGameInstance::StartPIEGameInstance (standalone), with the actors listed before play begins
		const FURL URL(nullptr, *GEditor->BuildPlayWorldURL(*PlayWorld->GetOutermost()->GetName(), false), TRAVEL_Absolute);
		UE_LOG(LogHNPlay, Display, TEXT("Local player made; URL %s"), *URL.ToString());
		if (!PlayWorld->SetGameMode(URL))
		{
			UE_LOG(LogHNPlay, Error, TEXT("The game mode could not be set"));
			Errors++;
			return 0;
		}
		PlayWorld->FlushLevelStreaming(EFlushLevelStreamingType::Visibility);
		PlayWorld->CreateAISystem();
		UE_LOG(LogHNPlay, Display, TEXT("Game mode %s; initializing the actors"), PlayWorld->GetAuthGameMode() ? *PlayWorld->GetAuthGameMode()->GetClass()->GetName() : TEXT("none"));
		PlayWorld->InitializeActorsForPlay(URL);
		UNavigationSystem::InitializeForWorld(PlayWorld, FNavigationSystemRunMode::PIEMode);
		UE_LOG(LogHNPlay, Display, TEXT("Actors initialized; spawning the player"));
		if (!Player->SpawnPlayActor(URL.ToString(1), Error, PlayWorld))
		{
			UE_LOG(LogHNPlay, Error, TEXT("The player could not be spawned: %s"), *Error);
			Errors++;
			return 0;
		}

		int32 Index = 0;
		for (FActorIterator It(PlayWorld); It; ++It, ++Index)
		{
			AActor* A = *It;
			bool bNative = false;
			for (UClass* C : LookupClasses)
			{
				bNative |= A->IsA(C);
			}
			if (FlatComponentClass)
			{
				TInlineComponentArray<UActorComponent*> Components;
				A->GetComponents(Components);
				for (UActorComponent* C : Components)
				{
					bNative |= C->IsA(FlatComponentClass);
				}
			}
			const bool bScript = ScriptCalls(A->GetClass(), FindSosed);
			const bool bSosed = SosedClass && A->IsA(SosedClass);
			if (bNative || bScript || bSosed || Index < 3)
			{
				UE_LOG(LogHNPlay, Display, TEXT("  begin play #%d %s (%s) net %d initialized %d%s%s%s"), Index, *A->GetName(), *A->GetClass()->GetName(),
					(int32)IsNetActorForPlay(A), (int32)A->IsActorInitialized(), bNative ? TEXT(" [native Neighbor lookup]") : TEXT(""),
					bScript ? TEXT(" [Blueprint calls FindSosed]") : TEXT(""), bSosed ? TEXT(" [NEIGHBOR]") : TEXT(""));
			}
		}
		UE_LOG(LogHNPlay, Display, TEXT("%d actors begin play"), Index);
		ListSosedObjects(TEXT("before play begins"));

		// (-nav: the navigation mesh, the BSP's collision, paths and the Neighbor's movement, every second)
		const bool bNav = FParse::Param(FCommandLine::Get(), TEXT("nav"));
		TMap<int32, TPair<int32, FVector>> TilesBefore;
		if (bNav)
		{
			UE_LOG(LogHNPlay, Display, TEXT("Navigation before play: %s"), *NavMeshStats(PlayWorld));
			UE_LOG(LogHNPlay, Display, TEXT("Navigation settings: %s"), *NavMeshSettings(PlayWorld));
			TilesBefore = NavMeshTiles(PlayWorld);
		}
		PlayWorld->BeginPlay();
		GameInstance->RemoveFromRoot();
		UE_LOG(LogHNPlay, Display, TEXT("Play began"));
		ListSosedObjects(TEXT("after play began"));
		if (FParse::Param(FCommandLine::Get(), TEXT("collision")))
		{
			CollisionReport(PlayWorld);
		}
		if (bNav)
		{
			UE_LOG(LogHNPlay, Display, TEXT("Navigation after BeginPlay: %s"), *NavMeshStats(PlayWorld));
			NavigationReport(PlayWorld);
		}

		const bool bWindows = FParse::Param(FCommandLine::Get(), TEXT("windows"));
		const bool bSpot = FParse::Param(FCommandLine::Get(), TEXT("spot"));
		FString SpotLast;
		int32 WindowsDone = 0, WindowsHit = 0;
		for (int32 Frame = 0; Frame < Frames; Frame++)
		{
			const float DeltaSeconds = 1.0f / 30.0f;
			PlayWorld->Tick(LEVELTICK_All, DeltaSeconds);
			FTicker::GetCoreTicker().Tick(DeltaSeconds);
			GFrameCounter++;
			// (-spot: the player in front of the Neighbor every 10 seconds, so that he sees him, hunts him and catches him)
			if (bSpot)
			{
				ASosed* Sosed = ASosed::FindSosed();
				AHuman* Human = AHuman::FindHuman();
				if (Sosed && Human)
				{
					if (Frame >= 60 && Frame % 300 == 60)
					{
						const FVector At = Sosed->GetActorLocation() + Sosed->GetActorForwardVector() * 400.0f;
						Human->SetActorLocation(At, false, nullptr, ETeleportType::TeleportPhysics);
						UE_LOG(LogHNPlay, Display, TEXT("t=%ds the player is put at %s, in front of the Neighbor at %s"), Frame / 30, *At.ToCompactString(), *Sosed->GetActorLocation().ToCompactString());
					}
					const int32 State = (int32)Sosed->GetState();
					UBehavior* Behavior = Sosed->GetBehavior();
					const FString Now = FString::Printf(TEXT("Neighbor state %d, behavior %s, zone %d; player dead %d"), State, Behavior ? *Behavior->GetClass()->GetName() : TEXT("none"), (int32)Sosed->m_nHumanZone, (int32)Human->IsDead());
					if (Now != SpotLast)
					{
						UE_LOG(LogHNPlay, Display, TEXT("t=%.1fs %s, %.0f away"), Frame / 30.0f, *Now, FVector::Dist(Sosed->GetActorLocation(), Human->GetActorLocation()));
						SpotLast = Now;
					}
				}
				else if (Frame == 0)
				{
					UE_LOG(LogHNPlay, Display, TEXT("No Neighbor (%d) or no player (%d)"), Sosed != nullptr, Human != nullptr);
				}
			}
			// (-windows: from the second second, one window every 15 frames)
			if (bWindows && Frame >= 30 && (Frame % 15) == 0)
			{
				const int32 Hit = HitWindowGlass(PlayWorld, WindowsDone);
				WindowsHit += Hit > 0 ? 1 : 0;
				WindowsDone += Hit >= 0 ? 1 : 0;
			}
			if (bNav && Frame % 30 == 29)
			{
				UE_LOG(LogHNPlay, Display, TEXT("t=%ds %s | %s"), (Frame + 1) / 30, *SosedState(PlayWorld), *NavMeshStats(PlayWorld));
			}
			if (bNav && Frame == 59)
			{
				// the tiles the generator rebuilt: polygons before and after, where
				TMap<int32, TPair<int32, FVector>> TilesAfter = NavMeshTiles(PlayWorld);
				int32 Changed = 0;
				for (const TPair<int32, TPair<int32, FVector>>& T : TilesBefore)
				{
					const TPair<int32, FVector>* After = TilesAfter.Find(T.Key);
					if (!After || After->Key != T.Value.Key)
					{
						Changed++;
						if (Changed <= 40)
						{
							UE_LOG(LogHNPlay, Display, TEXT("  tile %d at %s: %d -> %d polygons"), T.Key, *T.Value.Value.ToCompactString(), T.Value.Key, After ? After->Key : 0);
						}
					}
				}
				for (const TPair<int32, TPair<int32, FVector>>& T : TilesAfter)
				{
					if (!TilesBefore.Contains(T.Key) && ++Changed <= 40)
					{
						UE_LOG(LogHNPlay, Display, TEXT("  new tile %d at %s: %d polygons"), T.Key, *T.Value.Value.ToCompactString(), T.Value.Key);
					}
				}
				UE_LOG(LogHNPlay, Display, TEXT("Tiles changed in the first 2 seconds: %d"), Changed);
			}
		}
		UE_LOG(LogHNPlay, Display, TEXT("Played %d frames"), Frames);
		if (bWindows)
		{
			UE_LOG(LogHNPlay, Display, TEXT("Objects thrown at %d windows (%d with glass)"), WindowsDone, WindowsHit);
		}
		if (bNav)
		{
			NavigationReport(PlayWorld);
		}

		RestoreEditorWorld(World);
		GEditor->EndPlayMap();
		UE_LOG(LogHNPlay, Display, TEXT("Session %d ended"), Session);
	}

	for (FPreviewScene* Scene : Previews)
	{
		delete Scene;
	}
	return Sessions;
}
