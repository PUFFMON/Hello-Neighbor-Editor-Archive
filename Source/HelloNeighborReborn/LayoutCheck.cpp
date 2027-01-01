// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

// Compares the memory layout with the original Alpha 1 exe. Only a 64-bit Shipping game build has the same engine layout.

#include "HelloNeighborReborn.h"
#include "Framework/GestMgr.h"
#include "Framework/Types.h"
#include "Gameplay/Human/FlashlightComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/Alarm.h"
#include "Gameplay/Objects/Banana.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Bell.h"
#include "Gameplay/Objects/Binoculars.h"
#include "Gameplay/Objects/Board.h"
#include "Gameplay/Objects/BoardMagnet.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/BulbHolder.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Objects/Camtrol.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Device.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/DoorBell.h"
#include "Gameplay/Objects/DoorPart.h"
#include "Gameplay/Objects/Dummy.h"
#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Exit.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Floors.h"
#include "Gameplay/Objects/Fork.h"
#include "Gameplay/Objects/ForkSegment.h"
#include "Gameplay/Objects/Generator.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Lawnmower.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Nail.h"
#include "Gameplay/Objects/Nailpuller.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Perforator.h"
#include "Gameplay/Objects/Phone.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Objects/RemoveTV.h"
#include "Gameplay/Objects/Shark.h"
#include "Gameplay/Objects/Shovel.h"
#include "Gameplay/Objects/Simple.h"
#include "Gameplay/Objects/SimpleStatic.h"
#include "Gameplay/Objects/Socket.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Tomato.h"
#include "Gameplay/Objects/Wall.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/PuzzleSchool/Cockshot.h"
#include "Gameplay/PuzzleSchool/Rifle.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"
#include "Gameplay/PuzzleSchool/RifleStand.h"
#include "Gameplay/PuzzleSchool/RifleTube.h"
#include "Gameplay/PuzzleSchool/SchoolBoard.h"
#include "Gameplay/Scenarios/Scenario.h"
#include "Gameplay/Scenarios/Scenario1.h"
#include "Gameplay/Scenarios/ScenarioDream1.h"
#include "Gameplay/Scenarios/ScenarioDream2.h"
#include "Gameplay/Scenarios/ScenarioEnding.h"
#include "Gameplay/Scenarios/TasksPaper.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilters.h"
#include "Gameplay/Sosed/Point.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Traps.h"
#include "Gameplay/World/AmbienceVolume.h"
#include "Gameplay/World/LogicVolume.h"
#include "Gameplay/World/Music.h"
#include "Gameplay/World/Weather.h"
#include "HUD/GameplayHUD.h"
#include "HUD/MainmenuHUD.h"
#include "HelloNeighborRebornGameMode.h"
#include "UMG/Inventory.h"
#include "HUD/HudWidgets.h"

#if UE_BUILD_SHIPPING && !WITH_EDITOR && PLATFORM_WINDOWS && PLATFORM_64BITS

#define CHECK_SIZE(Type, Size) static_assert(sizeof(Type) == Size, "Size of " #Type " differs from Alpha 1")
#define CHECK_OFFSET(Type, Member, Offset) static_assert(STRUCT_OFFSET(Type, Member) == Offset, "Offset of " #Type "::" #Member " differs from Alpha 1")

CHECK_SIZE(AAlarm, 1080);
CHECK_SIZE(AAmbienceVolume, 904);
CHECK_SIZE(ABanana, 1072);
CHECK_SIZE(ABed, 1032);
CHECK_SIZE(ABell, 1048);
CHECK_SIZE(ABinoculars, 1048);
CHECK_SIZE(ABoard, 1144);
CHECK_SIZE(ABoardMagnet, 1040);
CHECK_SIZE(ABucket, 1048);
CHECK_SIZE(ABulb, 1056);
CHECK_SIZE(ABulbHolder, 1048);
CHECK_SIZE(ABullet, 1016);
CHECK_SIZE(ACaller, 1040);
CHECK_SIZE(ACamera, 1128);
CHECK_SIZE(ACamtrol, 1064);
CHECK_SIZE(AChair, 1072);
CHECK_SIZE(AChildPapep, 1024);
CHECK_SIZE(ACockshot, 1152);
CHECK_SIZE(ACupboard, 1296);
CHECK_SIZE(ADevice, 1016);
CHECK_SIZE(ADoor, 1312);
CHECK_SIZE(ADoorBell, 1048);
CHECK_SIZE(ADoorPart, 1016);
CHECK_SIZE(ADummy, 1016);
CHECK_SIZE(AElectric, 1016);
CHECK_SIZE(AElevator, 1208);
CHECK_SIZE(AExit, 1368);
CHECK_SIZE(AFlashlight, 1040);
CHECK_SIZE(AFlatActor, 1008);
CHECK_SIZE(AFloors, 1064);
CHECK_SIZE(AFork, 1096);
CHECK_SIZE(AForkSegment, 856);
CHECK_SIZE(AGameplayHUD, 1120);
CHECK_SIZE(AGenerator, 1024);
CHECK_SIZE(AGestMgr, 936);
CHECK_SIZE(AGrave, 1048);
CHECK_SIZE(AHandset, 1088);
CHECK_SIZE(AHelloNeighborRebornGameMode, 1128);
CHECK_SIZE(AHuman, 1728);
CHECK_SIZE(ALawnmower, 1072);
CHECK_SIZE(ALock, 1056);
CHECK_SIZE(ALockpick, 1040);
CHECK_SIZE(ALogicVolume, 904);
CHECK_SIZE(AMainmenuHUD, 1112);
CHECK_SIZE(AMantrap, 1088);
CHECK_SIZE(AMechanic, 1096);
CHECK_SIZE(AMusic, 976);
CHECK_SIZE(ANail, 1048);
CHECK_SIZE(ANailpuller, 1024);
CHECK_SIZE(AOutDoors, 1096);
CHECK_SIZE(APerforator, 1024);
CHECK_SIZE(APhone, 1056);
CHECK_SIZE(APoint, 856);
CHECK_SIZE(ARadio, 1064);
CHECK_SIZE(ARemoveTV, 1024);
CHECK_SIZE(ARifle, 1144);
CHECK_SIZE(ARifleButton, 1232);
CHECK_SIZE(ARifleScoreboard, 1064);
CHECK_SIZE(ARifleStand, 1064);
CHECK_SIZE(ARifleTube, 1096);
CHECK_SIZE(AScenario1, 1024);
CHECK_SIZE(AScenario, 864);
CHECK_SIZE(AScenarioDream1, 888);
CHECK_SIZE(AScenarioDream2, 864);
CHECK_SIZE(AScenarioEnding, 936);
CHECK_SIZE(ASchoolBoard, 1176);
CHECK_SIZE(AShark, 1048);
CHECK_SIZE(AShovel, 1024);
CHECK_SIZE(ASimple, 1024);
CHECK_SIZE(ASimpleStatic, 1032);
CHECK_SIZE(ASocket, 1048);
CHECK_SIZE(ASosed, 1840);
CHECK_SIZE(ASosedAIController, 1056);
CHECK_SIZE(AStand, 1288);
CHECK_SIZE(ASwitcher, 1144);
CHECK_SIZE(ATV, 1080);
CHECK_SIZE(ATasksPaper, 912);
CHECK_SIZE(ATomato, 1040);
CHECK_SIZE(ATraps, 960);
CHECK_SIZE(AWall, 1040);
CHECK_SIZE(AWater, 1080);
CHECK_SIZE(AWeather, 864);
CHECK_SIZE(AWindow, 1192);
CHECK_SIZE(UActionComponent, 208);
CHECK_SIZE(UApplyComponent, 208);
CHECK_SIZE(UElectricComponent, 280);
CHECK_SIZE(UFlashlightComponent, 944);
CHECK_SIZE(UFlatComponent, 496);
CHECK_SIZE(UHelperComponent, 360);
CHECK_SIZE(UInteractiveComponent, 232);
CHECK_SIZE(UInventory, 552);
CHECK_SIZE(UInventoryComponent, 216);
CHECK_SIZE(ULeftHandleComponent, 288);
CHECK_SIZE(UNavArea_Block, 64);
CHECK_SIZE(UNavArea_Door, 64);
CHECK_SIZE(UNavArea_Elevator, 64);
CHECK_SIZE(UNavArea_Long, 64);
CHECK_SIZE(UNavArea_Mechanic, 64);
CHECK_SIZE(UNavArea_OutDoors, 64);
CHECK_SIZE(UNavArea_Window, 64);
CHECK_SIZE(UNavArea_WindowLong, 64);
CHECK_SIZE(UNavQueryFilterDynamic, 64);
CHECK_SIZE(UNavQueryFilterStatic, 64);
CHECK_SIZE(USosedPathFollowingComponent, 640);
CHECK_SIZE(UWaterComponent, 352);
CHECK_SIZE(FCockshotMoveData, 32);
CHECK_SIZE(FCockshotStay, 8);
CHECK_SIZE(FDoorPartData, 12);
CHECK_SIZE(FFlatHandleData, 40);
CHECK_SIZE(FHeadData, 36);
CHECK_SIZE(FLightingData, 184);
CHECK_SIZE(FLocrot, 24);
CHECK_SIZE(FPaperDropData, 16);
CHECK_SIZE(FRoundAward, 16);
CHECK_SIZE(FRoundData, 16);
CHECK_SIZE(FRoundSpawn, 48);
CHECK_SIZE(FSosedAnimations, 288);
CHECK_SIZE(FSosedPoint, 32);
CHECK_SIZE(FSound, 16);
CHECK_SIZE(FStandPart, 24);

CHECK_OFFSET(AAlarm, StaticMeshComponent, 1008);
CHECK_OFFSET(AAlarm, AudioComponent, 1016);
CHECK_OFFSET(AAlarm, TickTockSound, 1024);
CHECK_OFFSET(AAlarm, AlarmSound, 1040);
CHECK_OFFSET(AAlarm, InteractiveComponent, 1056);
CHECK_OFFSET(AAmbienceVolume, Type, 896);
CHECK_OFFSET(ABanana, StaticMeshComponent, 1008);
CHECK_OFFSET(ABanana, MeshFullBanana, 1016);
CHECK_OFFSET(ABanana, MeshPellBanana, 1024);
CHECK_OFFSET(ABanana, InteractiveComponent, 1032);
CHECK_OFFSET(ABanana, TimeSlipping, 1040);
CHECK_OFFSET(ABed, StaticMeshComponent, 1008);
CHECK_OFFSET(ABed, ActionComponent, 1016);
CHECK_OFFSET(ABed, bPlayerBed, 1024);
CHECK_OFFSET(ABell, ApplyComponent, 1008);
CHECK_OFFSET(ABell, StaticMeshComponent, 1016);
CHECK_OFFSET(ABell, DeltaLocation, 1024);
CHECK_OFFSET(ABell, DeltaRotation, 1036);
CHECK_OFFSET(ABinoculars, StaticMeshComponent, 1008);
CHECK_OFFSET(ABinoculars, InteractiveComponent, 1016);
CHECK_OFFSET(ABinoculars, BinocularsFOV, 1024);
CHECK_OFFSET(ABoard, StaticMeshComponent, 1008);
CHECK_OFFSET(ABoard, Exit, 1016);
CHECK_OFFSET(ABoard, Slot, 1024);
CHECK_OFFSET(ABoard, Nail1Delta, 1028);
CHECK_OFFSET(ABoard, Nail2Delta, 1052);
CHECK_OFFSET(ABoard, Nail3Delta, 1076);
CHECK_OFFSET(ABoard, Nail4Delta, 1100);
CHECK_OFFSET(ABoardMagnet, StaticMeshComponent, 1008);
CHECK_OFFSET(ABoardMagnet, ApplyComponent, 1016);
CHECK_OFFSET(ABoardMagnet, Key, 1024);
CHECK_OFFSET(ABucket, StaticMeshComponent, 1008);
CHECK_OFFSET(ABucket, ApplyComponent, 1016);
CHECK_OFFSET(ABucket, Door, 1024);
CHECK_OFFSET(ABulb, StaticMeshComponent, 1016);
CHECK_OFFSET(ABulb, ApplyComponent, 1024);
CHECK_OFFSET(ABulb, BulbHolder, 1032);
CHECK_OFFSET(ABulbHolder, StaticMeshComponent, 1016);
CHECK_OFFSET(ABulbHolder, BulbDeltaLocation, 1024);
CHECK_OFFSET(ABulbHolder, BulbDeltaRotation, 1036);
CHECK_OFFSET(ABullet, StaticMeshComponent, 1008);
CHECK_OFFSET(ACaller, StaticMeshComponent, 1008);
CHECK_OFFSET(ACaller, Elevator, 1016);
CHECK_OFFSET(ACaller, Floor, 1024);
CHECK_OFFSET(ACaller, ActionComponent, 1032);
CHECK_OFFSET(ACamera, StaticMeshComponent, 1016);
CHECK_OFFSET(ACamera, SmokeComponent, 1024);
CHECK_OFFSET(ACamera, MaterialOff, 1032);
CHECK_OFFSET(ACamera, Sound, 1040);
CHECK_OFFSET(ACamera, MaterialOn, 1056);
CHECK_OFFSET(ACamtrol, StaticMeshComponent, 1016);
CHECK_OFFSET(ACamtrol, OffMaterial, 1024);
CHECK_OFFSET(ACamtrol, OffIndexes, 1032);
CHECK_OFFSET(ACamtrol, OnMaterials, 1048);
CHECK_OFFSET(AChair, StaticMeshComponent, 1008);
CHECK_OFFSET(AChair, ApplyComponent, 1016);
CHECK_OFFSET(AChair, Door, 1024);
CHECK_OFFSET(AChair, LockDoorDelta, 1032);
CHECK_OFFSET(AChildPapep, StaticMeshComponent, 1008);
CHECK_OFFSET(AChildPapep, bAircraft, 1016);
CHECK_OFFSET(ACockshot, SkeletalMeshComponent, 1016);
CHECK_OFFSET(ACockshot, ShowTime, 1024);
CHECK_OFFSET(ACockshot, HideTime, 1028);
CHECK_OFFSET(ACockshot, DieTime, 1032);
CHECK_OFFSET(ACockshot, MoveData, 1040);
CHECK_OFFSET(ADoor, StaticMeshComponent, 1008);
CHECK_OFFSET(ADoor, ActionComponent, 1016);
CHECK_OFFSET(ADoor, Part1StaticMeshComponent, 1024);
CHECK_OFFSET(ADoor, Part2StaticMeshComponent, 1032);
CHECK_OFFSET(ADoor, Part1Data, 1040);
CHECK_OFFSET(ADoor, Part2Data, 1052);
CHECK_OFFSET(ADoor, bFrontal, 1064);
CHECK_OFFSET(ADoor, BucketDeltaLocation, 1068);
CHECK_OFFSET(ADoor, BucketDeltaRotation, 1080);
CHECK_OFFSET(ADoor, DeltaCenterPoint, 1092);
CHECK_OFFSET(ADoor, ChairDeltaRotation, 1104);
CHECK_OFFSET(ADoor, LockDelta, 1116);
CHECK_OFFSET(ADoor, bCanChairLock, 1140);
CHECK_OFFSET(ADoor, MoveSound, 1144);
CHECK_OFFSET(ADoor, CreakOpenSound, 1160);
CHECK_OFFSET(ADoor, CreakCloseSound, 1176);
CHECK_OFFSET(ADoor, CantOpenSound, 1192);
CHECK_OFFSET(ADoor, KnockSound, 1208);
CHECK_OFFSET(ADoor, Chair, 1224);
CHECK_OFFSET(ADoorBell, StaticMeshComponent, 1016);
CHECK_OFFSET(ADoorBell, ActionComponent, 1024);
CHECK_OFFSET(ADoorBell, Sound, 1032);
CHECK_OFFSET(ADoorPart, StaticMeshComponent, 1008);
CHECK_OFFSET(ADummy, StaticMeshComponent, 1008);
CHECK_OFFSET(AElectric, ElectricComponent, 1008);
CHECK_OFFSET(AElevator, StaticMeshComponent, 1016);
CHECK_OFFSET(AElevator, Door1Component, 1024);
CHECK_OFFSET(AElevator, Door2Component, 1032);
CHECK_OFFSET(AElevator, FloorHeights, 1040);
CHECK_OFFSET(AElevator, FloorDoors, 1056);
CHECK_OFFSET(AElevator, Door1OpenDelta, 1072);
CHECK_OFFSET(AElevator, Door2OpenDelta, 1084);
CHECK_OFFSET(AElevator, LiftCenter, 1096);
CHECK_OFFSET(AElevator, PanelDeltaLocation, 1108);
CHECK_OFFSET(AElevator, PanelDeltaRotation, 1120);
CHECK_OFFSET(AElevator, PanelClass, 1136);
CHECK_OFFSET(AExit, Board1Delta, 1312);
CHECK_OFFSET(AExit, Board2Delta, 1336);
CHECK_OFFSET(AExit, Scenario, 1360);
CHECK_OFFSET(AFlashlight, StaticMeshComponent, 1008);
CHECK_OFFSET(AFlashlight, SpotlightComponent, 1016);
CHECK_OFFSET(AFlashlight, InteractiveComponent, 1024);
CHECK_OFFSET(AFlatActor, FlatComponent, 840);
CHECK_OFFSET(AFlatActor, WaterComponent, 848);
CHECK_OFFSET(AFlatActor, HelperComponent, 856);
CHECK_OFFSET(AFloors, StaticMeshComponent, 1008);
CHECK_OFFSET(AFloors, Button1Component, 1016);
CHECK_OFFSET(AFloors, Button2Component, 1024);
CHECK_OFFSET(AFloors, Button3Component, 1032);
CHECK_OFFSET(AFloors, Button4Component, 1040);
CHECK_OFFSET(AFloors, ActionComponent, 1048);
CHECK_OFFSET(AFloors, Elevator, 1056);
CHECK_OFFSET(AFork, StaticMeshComponent, 1016);
CHECK_OFFSET(AFork, CableComponent, 1024);
CHECK_OFFSET(AFork, ConstraintComponent, 1032);
CHECK_OFFSET(AFork, ChildElectric, 1040);
CHECK_OFFSET(AFork, ApplyComponent, 1048);
CHECK_OFFSET(AFork, Socket, 1056);
CHECK_OFFSET(AFork, CableActors, 1080);
CHECK_OFFSET(AForkSegment, ConstraintComponent, 840);
CHECK_OFFSET(AForkSegment, SphereComponent, 848);
CHECK_OFFSET(AGameplayHUD, CrossTexture, 1088);
CHECK_OFFSET(AGenerator, StaticMeshComponent, 1016);
CHECK_OFFSET(AGrave, StaticMeshComponent, 1008);
CHECK_OFFSET(AGrave, ActionBox, 1016);
CHECK_OFFSET(AGrave, Soil, 1024);
CHECK_OFFSET(AGrave, LinkMechanic, 1032);
CHECK_OFFSET(AHandset, StaticMeshComponent, 1008);
CHECK_OFFSET(AHandset, ApplyComponent, 1016);
CHECK_OFFSET(AHandset, InteractiveComponent, 1024);
CHECK_OFFSET(AHandset, CallSound, 1032);
CHECK_OFFSET(AHandset, BusySound, 1040);
CHECK_OFFSET(AHandset, BellSound, 1048);
CHECK_OFFSET(AHandset, AudioComponent, 1064);
CHECK_OFFSET(AHandset, Phone, 1072);
CHECK_OFFSET(AHuman, PassiveDistance, 1312);
CHECK_OFFSET(AHuman, ActiveDistance, 1316);
CHECK_OFFSET(AHuman, DieSound, 1320);
CHECK_OFFSET(AHuman, LeftHandleComponent, 1328);
CHECK_OFFSET(AHuman, InventoryComponent, 1336);
CHECK_OFFSET(AHuman, FlashlightComponent, 1344);
CHECK_OFFSET(AHuman, PostProcessMaterial, 1352);
CHECK_OFFSET(AHuman, RunStepSound, 1360);
CHECK_OFFSET(AHuman, CrouchStepSound, 1376);
CHECK_OFFSET(AHuman, WalkStepSound, 1392);
CHECK_OFFSET(AHuman, PostProcessMaterialDynamic, 1704);
CHECK_OFFSET(AHuman, EyePostProcessVolume, 1712);
CHECK_OFFSET(ALawnmower, StaticMeshComponent, 1008);
CHECK_OFFSET(ALawnmower, Wheel1, 1016);
CHECK_OFFSET(ALawnmower, Wheel2, 1024);
CHECK_OFFSET(ALawnmower, Wheel3, 1032);
CHECK_OFFSET(ALawnmower, Wheel4, 1040);
CHECK_OFFSET(ALawnmower, Knife, 1048);
CHECK_OFFSET(ALawnmower, InteractiveComponent, 1056);
CHECK_OFFSET(ALawnmower, ActionComponent, 1064);
CHECK_OFFSET(ALock, StaticMeshComponent, 1008);
CHECK_OFFSET(ALock, Door, 1016);
CHECK_OFFSET(ALock, Code, 1024);
CHECK_OFFSET(ALockpick, StaticMeshComponent, 1008);
CHECK_OFFSET(ALockpick, ApplyComponent, 1016);
CHECK_OFFSET(ALockpick, Code, 1024);
CHECK_OFFSET(ALogicVolume, Type, 896);
CHECK_OFFSET(AMainmenuHUD, NormalFont, 1088);
CHECK_OFFSET(AMainmenuHUD, SmallFont, 1096);
CHECK_OFFSET(AMantrap, StaticMeshComponent, 1008);
CHECK_OFFSET(AMantrap, ActionComponent, 1016);
CHECK_OFFSET(AMantrap, DefuseStaticMesh, 1024);
CHECK_OFFSET(AMantrap, Sound, 1032);
CHECK_OFFSET(AMantrap, ActivateStaticMesh, 1048);
CHECK_OFFSET(AMechanic, StaticMeshComponent, 1024);
CHECK_OFFSET(AMechanic, DeltaLocation, 1032);
CHECK_OFFSET(AMechanic, DeltaRotation, 1044);
CHECK_OFFSET(AMechanic, ActionTime, 1056);
CHECK_OFFSET(AMusic, AudioComponent, 840);
CHECK_OFFSET(AMusic, Day, 848);
CHECK_OFFSET(AMusic, Night, 856);
CHECK_OFFSET(AMusic, Morning, 864);
CHECK_OFFSET(AMusic, Evening, 872);
CHECK_OFFSET(AMusic, House, 880);
CHECK_OFFSET(AMusic, Attack, 888);
CHECK_OFFSET(AMusic, Hunt, 896);
CHECK_OFFSET(AMusic, Idle, 904);
CHECK_OFFSET(AMusic, Catch, 912);
CHECK_OFFSET(ANail, StaticMeshComponent, 1008);
CHECK_OFFSET(ANail, Board, 1016);
CHECK_OFFSET(ANail, Slot, 1024);
CHECK_OFFSET(ANailpuller, StaticMeshComponent, 1008);
CHECK_OFFSET(ANailpuller, ApplyComponent, 1016);
CHECK_OFFSET(AOutDoors, StaticMeshComponent, 1008);
CHECK_OFFSET(AOutDoors, Door1Component, 1016);
CHECK_OFFSET(AOutDoors, Door2Component, 1024);
CHECK_OFFSET(AOutDoors, Door1OpenDelta, 1032);
CHECK_OFFSET(AOutDoors, Door2OpenDelta, 1044);
CHECK_OFFSET(APerforator, StaticMeshComponent, 1008);
CHECK_OFFSET(APerforator, ApplyComponent, 1016);
CHECK_OFFSET(APhone, StaticMeshComponent, 1008);
CHECK_OFFSET(APhone, HandsetDeltaLocation, 1016);
CHECK_OFFSET(APhone, HandsetDeltaRotation, 1028);
CHECK_OFFSET(APhone, RelationPhone, 1040);
CHECK_OFFSET(APhone, Handset, 1048);
CHECK_OFFSET(APoint, SpriteComponent, 840);
CHECK_OFFSET(APoint, Type, 848);
CHECK_OFFSET(ARadio, StaticMeshComponent, 1008);
CHECK_OFFSET(ARadio, ActionComponent, 1016);
CHECK_OFFSET(ARadio, Sound, 1024);
CHECK_OFFSET(ARadio, AudioComponent, 1040);
CHECK_OFFSET(ARadio, InteractiveComponent, 1048);
CHECK_OFFSET(ARemoveTV, StaticMeshComponent, 1008);
CHECK_OFFSET(ARemoveTV, InteractiveComponent, 1016);
CHECK_OFFSET(ARifle, StaticMeshComponent, 1008);
CHECK_OFFSET(ARifle, ApplyComponent, 1016);
CHECK_OFFSET(ARifle, ActionComponent, 1024);
CHECK_OFFSET(ARifle, HumanDelta, 1032);
CHECK_OFFSET(ARifle, BulletDelta, 1044);
CHECK_OFFSET(ARifle, ShotDelay, 1056);
CHECK_OFFSET(ARifle, InteractiveComponent, 1064);
CHECK_OFFSET(ARifle, BulletClass, 1072);
CHECK_OFFSET(ARifleButton, Back1Zone, 1144);
CHECK_OFFSET(ARifleButton, Back2Zone, 1152);
CHECK_OFFSET(ARifleButton, Awards, 1160);
CHECK_OFFSET(ARifleButton, Rounds, 1176);
CHECK_OFFSET(ARifleScoreboard, StaticMeshComponent, 1016);
CHECK_OFFSET(ARifleScoreboard, Font, 1024);
CHECK_OFFSET(ARifleScoreboard, MaterialIndex, 1032);
CHECK_OFFSET(ARifleScoreboard, TextureRenderTarget2D, 1040);
CHECK_OFFSET(ARifleScoreboard, DynamicMaterial, 1048);
CHECK_OFFSET(ARifleStand, StaticMeshComponent, 1016);
CHECK_OFFSET(ARifleStand, RiffleDelta, 1024);
CHECK_OFFSET(ARifleTube, SkeletalMeshComponent, 1008);
CHECK_OFFSET(ARifleTube, DangerZoneBox, 1016);
CHECK_OFFSET(ARifleTube, OutZoneBox, 1024);
CHECK_OFFSET(ARifleTube, InZoneBox, 1032);
CHECK_OFFSET(ARifleTube, AnimationReturn, 1040);
CHECK_OFFSET(ARifleTube, AnimationAward, 1048);
CHECK_OFFSET(AScenario1, PlayerCar, 864);
CHECK_OFFSET(AScenario1, DestroyObjects, 872);
CHECK_OFFSET(AScenario1, DestroyFinishObjects, 888);
CHECK_OFFSET(AScenario1, TasksPaperClass, 904);
CHECK_OFFSET(AScenario1, Switcher, 912);
CHECK_OFFSET(AScenario1, ViewHouseZone, 920);
CHECK_OFFSET(AScenario1, MoveObjectsZone, 928);
CHECK_OFFSET(AScenario1, MoveObjects, 936);
CHECK_OFFSET(AScenario1, BinocularTexture, 952);
CHECK_OFFSET(AScenario, DreamIndex, 840);
CHECK_OFFSET(AScenarioDream1, RestoreObjects, 864);
CHECK_OFFSET(AScenarioEnding, RemoveObjects, 864);
CHECK_OFFSET(ASchoolBoard, StaticMeshComponent, 1008);
CHECK_OFFSET(ASchoolBoard, Slot1, 1016);
CHECK_OFFSET(ASchoolBoard, Slot1Key, 1024);
CHECK_OFFSET(ASchoolBoard, Slot2, 1040);
CHECK_OFFSET(ASchoolBoard, Slot2Key, 1048);
CHECK_OFFSET(ASchoolBoard, Slot3, 1064);
CHECK_OFFSET(ASchoolBoard, Slot3Key, 1072);
CHECK_OFFSET(ASchoolBoard, BoardZone, 1088);
CHECK_OFFSET(ASchoolBoard, DropZone, 1096);
CHECK_OFFSET(ASchoolBoard, TeacherZone, 1104);
CHECK_OFFSET(ASchoolBoard, Drops, 1112);
CHECK_OFFSET(ASchoolBoard, RewardClass, 1128);
CHECK_OFFSET(AShark, StaticMeshComponent, 1008);
CHECK_OFFSET(AShovel, StaticMeshComponent, 1008);
CHECK_OFFSET(AShovel, ApplyComponent, 1016);
CHECK_OFFSET(ASimple, StaticMeshComponent, 1008);
CHECK_OFFSET(ASimple, Class, 1016);
CHECK_OFFSET(ASimpleStatic, StaticMeshComponent, 1016);
CHECK_OFFSET(ASimpleStatic, Class, 1024);
CHECK_OFFSET(ASocket, StaticMeshComponent, 1016);
CHECK_OFFSET(ASocket, ForkDeltaLocation, 1024);
CHECK_OFFSET(ASocket, ForkDeltaRotation, 1036);
CHECK_OFFSET(ASosed, Animations, 1312);
CHECK_OFFSET(ASosed, Head, 1600);
CHECK_OFFSET(ASosed, StepSound, 1640);
CHECK_OFFSET(AStand, StaticMeshComponent, 1008);
CHECK_OFFSET(AStand, ActionComponent, 1016);
CHECK_OFFSET(AStand, Part1StaticMeshComponent, 1024);
CHECK_OFFSET(AStand, Part2StaticMeshComponent, 1032);
CHECK_OFFSET(AStand, Part3StaticMeshComponent, 1040);
CHECK_OFFSET(AStand, Part4StaticMeshComponent, 1048);
CHECK_OFFSET(AStand, Part1Data, 1056);
CHECK_OFFSET(AStand, Part2Data, 1080);
CHECK_OFFSET(AStand, Part3Data, 1104);
CHECK_OFFSET(AStand, Part4Data, 1128);
CHECK_OFFSET(ASwitcher, StaticMeshComponent, 1016);
CHECK_OFFSET(ASwitcher, PartComponent, 1024);
CHECK_OFFSET(ASwitcher, ActionComponent, 1032);
CHECK_OFFSET(ASwitcher, Delta, 1040);
CHECK_OFFSET(ASwitcher, Time, 1064);
CHECK_OFFSET(ASwitcher, OffSound, 1072);
CHECK_OFFSET(ASwitcher, OnSound, 1088);
CHECK_OFFSET(ATV, MaterialOn, 1016);
CHECK_OFFSET(ATV, StaticMeshComponent, 1024);
CHECK_OFFSET(ATV, ActionComponent, 1032);
CHECK_OFFSET(ATV, AudioComponent, 1040);
CHECK_OFFSET(ATV, Sound, 1048);
CHECK_OFFSET(ATV, MaterialOff, 1064);
CHECK_OFFSET(ATasksPaper, StaticMeshComponent, 840);
CHECK_OFFSET(ATasksPaper, Font, 848);
CHECK_OFFSET(ATasksPaper, Material, 856);
CHECK_OFFSET(ATasksPaper, BackTexture, 864);
CHECK_OFFSET(ATasksPaper, MaterialIndex, 872);
CHECK_OFFSET(ATasksPaper, TextureRenderTarget2D, 880);
CHECK_OFFSET(ATasksPaper, DynamicMaterial, 888);
CHECK_OFFSET(ATomato, StaticMeshComponent, 1008);
CHECK_OFFSET(ATomato, TomatoMesh, 1016);
CHECK_OFFSET(ATomato, TrashMesh, 1024);
CHECK_OFFSET(ATomato, bTrash, 1032);
CHECK_OFFSET(ATraps, MantrapClass, 840);
CHECK_OFFSET(ATraps, CameraClass, 848);
CHECK_OFFSET(ATraps, BucketClass, 856);
CHECK_OFFSET(ATraps, ChairClass, 864);
CHECK_OFFSET(ATraps, BarricadeClasses, 872);
CHECK_OFFSET(ATraps, TomatoClass, 888);
CHECK_OFFSET(AWall, StaticMeshComponent, 1008);
CHECK_OFFSET(AWater, CubeComponent, 1016);
CHECK_OFFSET(AWater, IceMaterial, 1024);
CHECK_OFFSET(AWater, WaterMaterial, 1032);
CHECK_OFFSET(AWater, Mode, 1040);
CHECK_OFFSET(AWeather, Lightings, 840);
CHECK_OFFSET(AWeather, Number, 856);
CHECK_OFFSET(AWindow, StaticMeshComponent, 1008);
CHECK_OFFSET(AWindow, GlassMeshComponent1, 1016);
CHECK_OFFSET(AWindow, GlassMeshComponent2, 1024);
CHECK_OFFSET(AWindow, GlassMeshComponent3, 1032);
CHECK_OFFSET(AWindow, BoardMeshComponent1, 1040);
CHECK_OFFSET(AWindow, BoardMeshComponent2, 1048);
CHECK_OFFSET(AWindow, BoardMeshComponent3, 1056);
CHECK_OFFSET(AWindow, GlassDestructibleMesh1, 1064);
CHECK_OFFSET(AWindow, GlassDestructibleMesh2, 1072);
CHECK_OFFSET(AWindow, GlassDestructibleMesh3, 1080);
CHECK_OFFSET(AWindow, bBoarded, 1088);
CHECK_OFFSET(AWindow, bCrashed1, 1089);
CHECK_OFFSET(AWindow, bCrashed2, 1090);
CHECK_OFFSET(AWindow, bCrashed3, 1091);
CHECK_OFFSET(AWindow, DeltaCenterPoint, 1092);
CHECK_OFFSET(AWindow, Sound, 1104);
CHECK_OFFSET(UElectricComponent, ElectricParents, 200);
CHECK_OFFSET(UElectricComponent, ElectricChilds, 216);
CHECK_OFFSET(UElectricComponent, bGenerator, 232);
CHECK_OFFSET(UElectricComponent, bLocalElectricity, 233);
CHECK_OFFSET(UFlatComponent, Mode, 200);
CHECK_OFFSET(UFlatComponent, Handle, 208);
CHECK_OFFSET(UFlatComponent, Type, 248);
CHECK_OFFSET(UFlatComponent, ItemIcon, 256);
CHECK_OFFSET(UFlatComponent, SosedPoint, 264);
CHECK_OFFSET(UFlatComponent, Restore, 296);
CHECK_OFFSET(UFlatComponent, CollideSound, 304);
CHECK_OFFSET(UInteractiveComponent, Type, 200);
CHECK_OFFSET(UInteractiveComponent, bInteract, 201);
CHECK_OFFSET(ULeftHandleComponent, KeepHeight, 200);
CHECK_OFFSET(UWaterComponent, Reaction, 328);
CHECK_OFFSET(FCockshotMoveData, Stays, 16);
CHECK_OFFSET(FCockshotMoveData, BackNumber, 12);
CHECK_OFFSET(FCockshotMoveData, HidePercent, 8);
CHECK_OFFSET(FCockshotMoveData, ShowPercent, 4);
CHECK_OFFSET(FCockshotMoveData, Speed, 0);
CHECK_OFFSET(FCockshotStay, Percent, 4);
CHECK_OFFSET(FCockshotStay, Time, 0);
CHECK_OFFSET(FDoorPartData, DeltaRatation, 0);
CHECK_OFFSET(FFlatHandleData, SosedSocket, 24);
CHECK_OFFSET(FFlatHandleData, Location, 12);
CHECK_OFFSET(FFlatHandleData, Rotation, 0);
CHECK_OFFSET(FHeadData, AngleHeight, 32);
CHECK_OFFSET(FHeadData, AngleWidth, 28);
CHECK_OFFSET(FHeadData, Distance, 24);
CHECK_OFFSET(FHeadData, DeltaRotation, 12);
CHECK_OFFSET(FHeadData, DeltaLocation, 0);
CHECK_OFFSET(FLightingData, WindSpeed, 180);
CHECK_OFFSET(FLightingData, WindStrength, 176);
CHECK_OFFSET(FLightingData, AtmoDefaultLightColor, 172);
CHECK_OFFSET(FLightingData, AtmoDefaultBrightness, 168);
CHECK_OFFSET(FLightingData, AtmoSunDiscScale, 164);
CHECK_OFFSET(FLightingData, AtmoStartDistance, 160);
CHECK_OFFSET(FLightingData, AtmoGroundOffset, 156);
CHECK_OFFSET(FLightingData, AtmoDistanceOffset, 152);
CHECK_OFFSET(FLightingData, AtmoAltitudeScale, 148);
CHECK_OFFSET(FLightingData, AtmoDistanceScale, 144);
CHECK_OFFSET(FLightingData, AtmoDensityOffset, 140);
CHECK_OFFSET(FLightingData, AtmoDensityMultiplier, 136);
CHECK_OFFSET(FLightingData, AtmoFogMultiplier, 132);
CHECK_OFFSET(FLightingData, AtmoSunMultiplier, 128);
CHECK_OFFSET(FLightingData, SkySphereOverallColor, 112);
CHECK_OFFSET(FLightingData, SkySphereCloudColor, 96);
CHECK_OFFSET(FLightingData, SkySphereHorizonColor, 80);
CHECK_OFFSET(FLightingData, SkySphereZenitColor, 64);
CHECK_OFFSET(FLightingData, SkySphereHorizonFalloff, 60);
CHECK_OFFSET(FLightingData, SkySphereSunHeight, 56);
CHECK_OFFSET(FLightingData, SkySphereStarsBrightness, 52);
CHECK_OFFSET(FLightingData, SkySphereCloudOpacity, 48);
CHECK_OFFSET(FLightingData, SkySphereCloudSpeed, 44);
CHECK_OFFSET(FLightingData, SkySphereSunBrightness, 40);
CHECK_OFFSET(FLightingData, SkySphereBySunPosition, 36);
CHECK_OFFSET(FLightingData, SkyLightColor, 32);
CHECK_OFFSET(FLightingData, SkyLightIntencity, 28);
CHECK_OFFSET(FLightingData, DirLightBloom, 24);
CHECK_OFFSET(FLightingData, DirLightTemperature, 20);
CHECK_OFFSET(FLightingData, DirLightColor, 16);
CHECK_OFFSET(FLightingData, DirLightIntencity, 12);
CHECK_OFFSET(FLightingData, DirLightRotation, 0);
CHECK_OFFSET(FLocrot, Rotation, 12);
CHECK_OFFSET(FLocrot, Location, 0);
CHECK_OFFSET(FPaperDropData, Speed, 8);
CHECK_OFFSET(FPaperDropData, Class, 0);
CHECK_OFFSET(FRoundAward, AwardClass, 8);
CHECK_OFFSET(FRoundAward, MinScore, 0);
CHECK_OFFSET(FRoundData, Spawns, 0);
CHECK_OFFSET(FRoundSpawn, CockshotClass, 40);
CHECK_OFFSET(FRoundSpawn, MoveData, 8);
CHECK_OFFSET(FRoundSpawn, PauseTime, 0);
CHECK_OFFSET(FSosedAnimations, CountTime, 280);
CHECK_OFFSET(FSosedAnimations, LookAround, 272);
CHECK_OFFSET(FSosedAnimations, Slipping, 264);
CHECK_OFFSET(FSosedAnimations, SlipAndFall, 256);
CHECK_OFFSET(FSosedAnimations, KnockDoor, 248);
CHECK_OFFSET(FSosedAnimations, BedLook, 240);
CHECK_OFFSET(FSosedAnimations, BedLookTake, 232);
CHECK_OFFSET(FSosedAnimations, BedLookStart, 224);
CHECK_OFFSET(FSosedAnimations, OpenDoubleDoor, 216);
CHECK_OFFSET(FSosedAnimations, Mantrap, 208);
CHECK_OFFSET(FSosedAnimations, WashHands, 200);
CHECK_OFFSET(FSosedAnimations, BathOpen, 192);
CHECK_OFFSET(FSosedAnimations, BathOut, 184);
CHECK_OFFSET(FSosedAnimations, BathIn, 176);
CHECK_OFFSET(FSosedAnimations, BathWash, 168);
CHECK_OFFSET(FSosedAnimations, FloorStart, 160);
CHECK_OFFSET(FSosedAnimations, FloorMove, 152);
CHECK_OFFSET(FSosedAnimations, FloorAction, 144);
CHECK_OFFSET(FSosedAnimations, PourFlowers, 136);
CHECK_OFFSET(FSosedAnimations, BedEnd, 128);
CHECK_OFFSET(FSosedAnimations, BedStart, 120);
CHECK_OFFSET(FSosedAnimations, Standup, 112);
CHECK_OFFSET(FSosedAnimations, Sitdown, 104);
CHECK_OFFSET(FSosedAnimations, TVRandom3, 96);
CHECK_OFFSET(FSosedAnimations, TVRandom2, 88);
CHECK_OFFSET(FSosedAnimations, TVRandom1, 80);
CHECK_OFFSET(FSosedAnimations, TVSit, 72);
CHECK_OFFSET(FSosedAnimations, TVStart, 64);
CHECK_OFFSET(FSosedAnimations, Training2, 56);
CHECK_OFFSET(FSosedAnimations, Training1, 48);
CHECK_OFFSET(FSosedAnimations, Choke, 40);
CHECK_OFFSET(FSosedAnimations, JumpEnd, 32);
CHECK_OFFSET(FSosedAnimations, JumpLoop, 24);
CHECK_OFFSET(FSosedAnimations, JumpStart, 16);
CHECK_OFFSET(FSosedAnimations, OpenDoor, 8);
CHECK_OFFSET(FSosedAnimations, BaseBlueprintClass, 0);
CHECK_OFFSET(FSosedPoint, AnimName, 16);
CHECK_OFFSET(FSosedPoint, DeltaLocation, 4);
CHECK_OFFSET(FSosedPoint, DeltaRotationYaw, 0);
CHECK_OFFSET(FSound, Sound, 8);
CHECK_OFFSET(FSound, Category, 0);
CHECK_OFFSET(FStandPart, DeltaRotation, 12);
CHECK_OFFSET(FStandPart, DeltaLocation, 0);

// Members the editor does not see, decoded in stage 2
CHECK_OFFSET(AHuman, bDropPressed, 1408);
CHECK_OFFSET(AHuman, DropTime, 1416);
CHECK_OFFSET(AHuman, GameplayHUD, 1424);
CHECK_OFFSET(AHuman, Mantrap, 1432);
CHECK_OFFSET(AHuman, JumpTimes, 1440);
CHECK_OFFSET(AHuman, bShake, 1456);
CHECK_OFFSET(AHuman, ShakePhase, 1460);
CHECK_OFFSET(AHuman, ShakeAmplitude, 1464);
CHECK_OFFSET(AHuman, ShakeRotation, 1468);
CHECK_OFFSET(AHuman, CupboardState, 1480);
CHECK_OFFSET(AHuman, CupboardBlend, 1484);
CHECK_OFFSET(AHuman, Cupboard, 1488);
CHECK_OFFSET(AHuman, CupboardFrom, 1496);
CHECK_OFFSET(AHuman, CupboardTo, 1508);
CHECK_OFFSET(AHuman, CupboardInput, 1520);
CHECK_OFFSET(AHuman, CupboardTime, 1532);
CHECK_OFFSET(AHuman, BedState, 1536);
CHECK_OFFSET(AHuman, Bed, 1544);
CHECK_OFFSET(AHuman, BedFrom, 1552);
CHECK_OFFSET(AHuman, BedTo, 1564);
CHECK_OFFSET(AHuman, BedEyeHeight, 1576);
CHECK_OFFSET(AHuman, BedOldEyeHeight, 1580);
CHECK_OFFSET(AHuman, BedBlend, 1584);
CHECK_OFFSET(AHuman, BedTime, 1588);
CHECK_OFFSET(AHuman, CaughtState, 1592);
CHECK_OFFSET(AHuman, CaughtRotation, 1596);
CHECK_OFFSET(AHuman, CaughtBlend, 1608);
CHECK_OFFSET(AHuman, CaughtLookAt, 1612);
CHECK_OFFSET(AHuman, bEyeEffect, 1624);
CHECK_OFFSET(AHuman, bEyeEffectReached, 1628);
CHECK_OFFSET(AHuman, EyeEffectTime, 1632);
CHECK_OFFSET(AHuman, EyeColorGamma, 1636);
CHECK_OFFSET(AHuman, EyeDepthOfFieldScale, 1648);
CHECK_OFFSET(AHuman, bCrouched, 1652);
CHECK_OFFSET(AHuman, StandHalfHeight, 1656);
CHECK_OFFSET(AHuman, LastStepLocation, 1660);
CHECK_OFFSET(AHuman, StepDistance, 1672);
CHECK_OFFSET(AHuman, Mode, 1676);
CHECK_OFFSET(AHuman, bWantRun, 1680);
CHECK_OFFSET(AHuman, bRunning, 1681);
CHECK_OFFSET(AHuman, RunPhase, 1684);
CHECK_OFFSET(AHuman, RunEyeHeight, 1688);
CHECK_OFFSET(AHuman, DefaultEyeHeight, 1692);
CHECK_OFFSET(AHuman, BananaSlip, 1696);
CHECK_OFFSET(ULeftHandleComponent, Human, 208);
CHECK_OFFSET(ULeftHandleComponent, Item, 216);
CHECK_OFFSET(ULeftHandleComponent, State, 224);
CHECK_OFFSET(ULeftHandleComponent, RiseOffset, 228);
CHECK_OFFSET(ULeftHandleComponent, SwayPhase, 232);
CHECK_OFFSET(ULeftHandleComponent, WobblePhase, 236);
CHECK_OFFSET(ULeftHandleComponent, WobbleAmplitude, 240);
CHECK_OFFSET(ULeftHandleComponent, HeightOffset, 244);
CHECK_OFFSET(ULeftHandleComponent, InventorySlot, 248);
CHECK_OFFSET(ULeftHandleComponent, Released, 256);
CHECK_OFFSET(UFlatComponent, OnModeChanged, 320);
CHECK_OFFSET(UFlatComponent, OnCollide, 352);
CHECK_OFFSET(UFlatComponent, bRemoveOnReset, 384);
CHECK_OFFSET(UFlatComponent, PendingMode, 385);
CHECK_OFFSET(UFlatComponent, PendingTime, 388);
CHECK_OFFSET(UFlatComponent, ThrowVelocity, 392);
CHECK_OFFSET(UFlatComponent, ThrowDelay, 404);
CHECK_OFFSET(UFlatComponent, DefaultLinearDamping, 408);
CHECK_OFFSET(UFlatComponent, DefaultAngularDamping, 412);
CHECK_OFFSET(UFlatComponent, DefaultAffectNavigation, 416);
CHECK_OFFSET(AFlatActor, SosedCheckTime, 864);
CHECK_OFFSET(AFlatActor, Sosed, 872);
CHECK_OFFSET(AFlatActor, bSeenBySosed, 880);
CHECK_OFFSET(AFlatActor, CollideSoundTime, 884);
CHECK_OFFSET(AFlatActor, SavedAttachParent, 888);
CHECK_OFFSET(AFlatActor, SavedMode, 904);
CHECK_OFFSET(AFlatActor, SavedLocation, 908);
CHECK_OFFSET(AFlatActor, SavedRotation, 932);
CHECK_OFFSET(AFlatActor, SavedRelativeLocation, 956);
CHECK_OFFSET(AFlatActor, SavedRelativeRotation, 980);
CHECK_OFFSET(UInventory, Slots, 512);
CHECK_OFFSET(UInventory, Items, 528);
CHECK_OFFSET(UInventory, Selected, 544);
CHECK_OFFSET(UInventoryComponent, Items, 200);
CHECK_OFFSET(UActionComponent, OnAction, 200);
CHECK_OFFSET(UApplyComponent, OnApply, 200);
CHECK_OFFSET(UInteractiveComponent, OnInteractOn, 208);
CHECK_OFFSET(UInteractiveComponent, OnInteractOff, 216);
CHECK_OFFSET(UInteractiveComponent, bDefaultInteract, 224);
CHECK_OFFSET(UHelperComponent, OnSaveState, 200);
CHECK_OFFSET(UHelperComponent, OnLoadState, 232);
CHECK_OFFSET(UHelperComponent, OnCompareState, 264);
CHECK_OFFSET(UHelperComponent, OnLoadGame, 296);
CHECK_OFFSET(UHelperComponent, OnSaveGame, 328);
CHECK_OFFSET(AHelloNeighborRebornGameMode, OnResetRound, 1072);
CHECK_OFFSET(AMantrap, bSprung, 1056);
CHECK_OFFSET(AMantrap, Host, 1080);
CHECK_OFFSET(AFlashlight, Human, 1032);
CHECK_OFFSET(ABinoculars, bZooming, 1028);
CHECK_OFFSET(ABinoculars, DefaultFOV, 1032);
CHECK_OFFSET(ABinoculars, Human, 1040);
CHECK_OFFSET(ABanana, Human, 1048);
CHECK_OFFSET(ABanana, Neighbour, 1056);
CHECK_OFFSET(ABanana, bPeel, 1064);
CHECK_OFFSET(ATomato, bSavedTrash, 1033);

// Members the editor does not see, decoded in stage 3
CHECK_OFFSET(UElectricComponent, OnTurnOn, 240);
CHECK_OFFSET(UElectricComponent, OnTurnOff, 248);
CHECK_OFFSET(UElectricComponent, OnSetOn, 256);
CHECK_OFFSET(UElectricComponent, OnSetOff, 264);
CHECK_OFFSET(UElectricComponent, bDefaultLocalElectricity, 272);
CHECK_OFFSET(AFork, SavedSocket, 1064);
CHECK_OFFSET(AFork, CableActors, 1080);
CHECK_OFFSET(ASwitcher, State, 1104);
CHECK_OFFSET(ASwitcher, bSavedOff, 1108);
CHECK_OFFSET(ASwitcher, StartLocation, 1112);
CHECK_OFFSET(ASwitcher, StartRotation, 1124);
CHECK_OFFSET(ASwitcher, Blend, 1136);
CHECK_OFFSET(ABulb, SavedHolder, 1040);
CHECK_OFFSET(AAlarm, State, 1064);
CHECK_OFFSET(AAlarm, SoundTime, 1068);
CHECK_OFFSET(AAlarm, bBySosed, 1072);
CHECK_OFFSET(AAlarm, Time, 1076);
CHECK_OFFSET(ACamera, Human, 1064);
CHECK_OFFSET(ACamera, State, 1072);
CHECK_OFFSET(ACamera, Direction, 1076);
CHECK_OFFSET(ACamera, LookTime, 1088);
CHECK_OFFSET(ACamera, bSeesHuman, 1092);
CHECK_OFFSET(ACamera, bCamtrolOn, 1093);
CHECK_OFFSET(ACamera, SavedState, 1096);
CHECK_OFFSET(ACamera, SavedDirection, 1104);
CHECK_OFFSET(ATV, SoundTime, 1072);
CHECK_OFFSET(ATV, bBySosed, 1076);
CHECK_OFFSET(ARadio, SoundTime, 1056);
CHECK_OFFSET(ARadio, bBySosed, 1060);
CHECK_OFFSET(AHandset, State, 1080);
CHECK_OFFSET(AHandset, SoundTime, 1084);
CHECK_OFFSET(AMechanic, State, 1060);
CHECK_OFFSET(AMechanic, StartLocation, 1064);
CHECK_OFFSET(AMechanic, StartRotation, 1076);
CHECK_OFFSET(AMechanic, Blend, 1088);
CHECK_OFFSET(AOutDoors, NavLink, 1056);
CHECK_OFFSET(AOutDoors, State, 1064);
CHECK_OFFSET(AOutDoors, Blend, 1068);
CHECK_OFFSET(AOutDoors, Door1Start, 1072);
CHECK_OFFSET(AOutDoors, Door2Start, 1084);
CHECK_OFFSET(AElevator, NavLinks, 1144);
CHECK_OFFSET(AElevator, bArrived, 1160);
CHECK_OFFSET(AElevator, DoorState, 1164);
CHECK_OFFSET(AElevator, CurrentFloor, 1168);
CHECK_OFFSET(AElevator, TargetFloor, 1172);
CHECK_OFFSET(AElevator, DoorBlend, 1176);
CHECK_OFFSET(AElevator, Door1Start, 1180);
CHECK_OFFSET(AElevator, Door2Start, 1192);
CHECK_OFFSET(AStand, PartState, 1152);
CHECK_OFFSET(AStand, PartStartRotation, 1168);
CHECK_OFFSET(AStand, PartStartLocation, 1216);
CHECK_OFFSET(AStand, PartBlend, 1264);
CHECK_OFFSET(AStand, bSavedClosed, 1280);
CHECK_OFFSET(ACupboard, Human, 1288);
CHECK_OFFSET(ADoor, NavLinks, 1232);
CHECK_OFFSET(ADoor, PartState, 1248);
CHECK_OFFSET(ADoor, PartStartRotation, 1256);
CHECK_OFFSET(ADoor, PartBlend, 1280);
CHECK_OFFSET(ADoor, NavTime, 1288);
CHECK_OFFSET(ADoor, bLocked, 1292);
CHECK_OFFSET(ADoor, bUsedBySosed, 1293);
CHECK_OFFSET(ADoor, bBroken, 1294);
CHECK_OFFSET(ADoor, Sosed, 1296);
CHECK_OFFSET(ADoor, bSosedHunting, 1304);
CHECK_OFFSET(ADoor, bSavedClosed, 1305);
CHECK_OFFSET(ADoor, bSavedBroken, 1309);
CHECK_OFFSET(AWindow, NavLinks, 1120);
CHECK_OFFSET(AWindow, Sosed, 1136);
CHECK_OFFSET(AWindow, bNoNavLinks, 1144);
CHECK_OFFSET(AWindow, RecentHits, 1152);
CHECK_OFFSET(AWindow, bSavedBoarded, 1184);
CHECK_OFFSET(AWindow, bSavedCrashed1, 1186);
CHECK_OFFSET(AWindow, bSavedCrashed2, 1188);
CHECK_OFFSET(AWindow, bSavedCrashed3, 1190);
CHECK_OFFSET(ALock, SavedDoor, 1040);
CHECK_OFFSET(ABucket, SavedDoor, 1032);
CHECK_OFFSET(AChair, SavedDoor, 1056);
CHECK_OFFSET(AMantrap, Human, 1064);
CHECK_OFFSET(AMantrap, Sosed, 1072);
CHECK_OFFSET(AMantrap, bSavedArmed, 1081);
CHECK_OFFSET(AMantrap, SavedHost, 1083);
CHECK_OFFSET(ABoard, SavedExit, 1128);
CHECK_OFFSET(ANail, SavedBoard, 1032);
CHECK_OFFSET(AGrave, Digs, 1040);
CHECK_OFFSET(AWall, State, 1016);
CHECK_OFFSET(AWall, Direction, 1020);
CHECK_OFFSET(AWall, Distance, 1032);
CHECK_OFFSET(AWall, Time, 1036);
CHECK_OFFSET(UWaterComponent, OnEnterWater, 200);
CHECK_OFFSET(UWaterComponent, OnLeaveWater, 232);
CHECK_OFFSET(UWaterComponent, OnEnterIce, 264);
CHECK_OFFSET(UWaterComponent, OnLeaveIce, 296);
CHECK_OFFSET(UWaterComponent, State, 332);
CHECK_OFFSET(UWaterComponent, Waters, 336);
CHECK_OFFSET(AWater, Items, 1048);
CHECK_OFFSET(AWater, PhysicsVolume, 1064);
CHECK_OFFSET(AWater, bItemsFound, 1072);
CHECK_OFFSET(AShark, Water, 1016);
CHECK_OFFSET(AShark, Human, 1024);
CHECK_OFFSET(AShark, Target, 1032);
CHECK_OFFSET(AShark, TargetTime, 1044);

// Members and tasks of the neighbour, decoded in stage 4. The sizes of the tasks are the ones the exe allocates.
CHECK_SIZE(FTrapPlace, 88);
CHECK_SIZE(FTrapCrossing, 16);
CHECK_SIZE(FSosedMemory, 40);
CHECK_SIZE(FDoorToClose, 24);
CHECK_SIZE(FAnimTask, 136);
CHECK_SIZE(FWaitTask, 128);
CHECK_SIZE(FWaitChangeTask, 152);
CHECK_SIZE(FActionTask, 144);
CHECK_SIZE(FLookAroundTask, 152);
CHECK_SIZE(FRestoreTask, 136);
CHECK_SIZE(FTakeTask, 152);
CHECK_SIZE(FMantrapTask, 128);
CHECK_SIZE(FSlippingToBananaTask, 136);
CHECK_SIZE(FInsideCupboardTask, 136);
CHECK_SIZE(FUnderBedTask, 136);
CHECK_SIZE(FMoveDirTask, 160);
CHECK_SIZE(FMoveLowTask, 216);
CHECK_SIZE(FMoveTask, 224);
CHECK_SIZE(FJumpTask, 184);
CHECK_SIZE(FDoorTask, 152);
CHECK_SIZE(FElevatorTask, 168);
CHECK_SIZE(FIdleTask, 128);
CHECK_SIZE(FHuntTask, 136);
CHECK_SIZE(FAttackTask, 136);
CHECK_SIZE(FInterceptTask, 120);
CHECK_SIZE(FAmbushTask, 128);
CHECK_SIZE(FReactionTask, 184);
CHECK_SIZE(FPerambulationTask, 144);
CHECK_SIZE(FPatrulTask, 168);
CHECK_SIZE(FAppleTask, 152);
CHECK_SIZE(FTostTask, 168);
CHECK_SIZE(FRelaxationTask, 144);
CHECK_SIZE(FSleepTask, 136);
CHECK_SIZE(FWashBodyTask, 136);
CHECK_SIZE(FRadioTask, 152);
CHECK_SIZE(FFlowersTask, 152);
CHECK_SIZE(FFloorTask, 168);
CHECK_SIZE(FBedTask, 176);
CHECK_SIZE(FJerksTask, 144);
CHECK_OFFSET(ASosed, Human, 1648);
CHECK_OFFSET(ASosed, Sight, 1656);
CHECK_OFFSET(ASosed, NoticeTime, 1660);
CHECK_OFFSET(ASosed, HeadOverride, 1664);
CHECK_OFFSET(ASosed, FirstHand, 1720);
CHECK_OFFSET(ASosed, SecondHand, 1728);
CHECK_OFFSET(ASosed, Suspicion, 1736);
CHECK_OFFSET(ASosed, StepTime, 1740);
CHECK_OFFSET(ASosed, Memories, 1744);
CHECK_OFFSET(ASosed, TouchedItems, 1776);
CHECK_OFFSET(ASosed, DoorsToClose, 1808);
CHECK_OFFSET(ASosed, StuckCount, 1824);
CHECK_OFFSET(ASosed, StuckTime, 1828);
CHECK_OFFSET(ASosed, RootTask, 1832);
CHECK_OFFSET(ATraps, Human, 896);
CHECK_OFFSET(ATraps, Path, 904);
CHECK_OFFSET(ATraps, Places, 920);
CHECK_OFFSET(ATraps, Crossings, 936);
CHECK_OFFSET(ATraps, PathTime, 952);
CHECK_OFFSET(ATraps, MaxWeight, 956);
CHECK_OFFSET(FTrapPlace, Door, 0);
CHECK_OFFSET(FTrapPlace, Window, 8);
CHECK_OFFSET(FTrapPlace, Cupboard, 16);
CHECK_OFFSET(FTrapPlace, Bed, 24);
CHECK_OFFSET(FTrapPlace, Point, 32);
CHECK_OFFSET(FTrapPlace, Location, 40);
CHECK_OFFSET(FTrapPlace, Weight, 52);
CHECK_OFFSET(FTrapPlace, VisitTime, 56);
CHECK_OFFSET(FTrapPlace, VisitCount, 64);
CHECK_OFFSET(FTrapPlace, bInside, 68);
CHECK_OFFSET(FTrapPlace, Items, 72);
CHECK_OFFSET(FSosedMemory, Sound, 8);
CHECK_OFFSET(FSosedMemory, Location, 24);
CHECK_OFFSET(FSosedMemory, Time, 36);
CHECK_OFFSET(FSosedTask, Sosed, 8);
CHECK_OFFSET(FSosedTask, Stack, 16);
CHECK_OFFSET(FSosedTask, Deferred, 48);
CHECK_OFFSET(FSosedTask, Pending, 80);
CHECK_OFFSET(FSosedTask, bFinished, 88);
CHECK_OFFSET(FSosedTask, Name, 96);
CHECK_OFFSET(FSosedTask, bAutoRemove, 112);
CHECK_OFFSET(FSosedTask, bStarted, 113);
CHECK_OFFSET(FSosedTask, bSuccess, 114);
CHECK_OFFSET(FAnimTask, Loops, 120);
CHECK_OFFSET(FAnimTask, bResetAnimation, 124);
CHECK_OFFSET(FAnimTask, Animation, 128);
CHECK_OFFSET(FActionTask, Mechanic, 128);
CHECK_OFFSET(FActionTask, Target, 136);
CHECK_OFFSET(FWaitChangeTask, Mechanic, 120);
CHECK_OFFSET(FWaitChangeTask, Stand, 128);
CHECK_OFFSET(FWaitChangeTask, bBefore, 136);
CHECK_OFFSET(FLookAroundTask, Target, 120);
CHECK_OFFSET(FLookAroundTask, State, 128);
CHECK_OFFSET(FLookAroundTask, Time, 132);
CHECK_OFFSET(FLookAroundTask, TurnTime, 136);
CHECK_OFFSET(FLookAroundTask, Location, 140);
CHECK_OFFSET(FTakeTask, Item, 128);
CHECK_OFFSET(FTakeTask, Stand, 136);
CHECK_OFFSET(FTakeTask, bFirstHand, 144);
CHECK_OFFSET(FMoveDirTask, Target, 120);
CHECK_OFFSET(FMoveDirTask, StuckTime, 144);
CHECK_OFFSET(FMoveDirTask, bHasYaw, 148);
CHECK_OFFSET(FMoveDirTask, Yaw, 152);
CHECK_OFFSET(FMoveLowTask, PathFollowing, 128);
CHECK_OFFSET(FMoveLowTask, Location, 136);
CHECK_OFFSET(FMoveLowTask, Goal, 148);
CHECK_OFFSET(FMoveLowTask, Target, 160);
CHECK_OFFSET(FMoveLowTask, bStatic, 168);
CHECK_OFFSET(FMoveLowTask, MoveFinishedHandle, 176);
CHECK_OFFSET(FMoveLowTask, MoveRequest, 184);
CHECK_OFFSET(FMoveLowTask, PathQuery, 188);
CHECK_OFFSET(FMoveLowTask, StuckTime, 192);
CHECK_OFFSET(FMoveLowTask, Filter, 200);
CHECK_OFFSET(FMoveTask, Target, 128);
CHECK_OFFSET(FMoveTask, Location, 136);
CHECK_OFFSET(FMoveTask, PathSegmentHandle, 152);
CHECK_OFFSET(FMoveTask, PathFollowing, 160);
CHECK_OFFSET(FMoveTask, Switcher, 168);
CHECK_OFFSET(FMoveTask, Mechanic, 176);
CHECK_OFFSET(FMoveTask, TriedSwitchers, 184);
CHECK_OFFSET(FMoveTask, bHasYaw, 216);
CHECK_OFFSET(FMoveTask, Yaw, 220);
CHECK_OFFSET(FJumpTask, Height, 124);
CHECK_OFFSET(FJumpTask, Target, 128);
CHECK_OFFSET(FJumpTask, From, 140);
CHECK_OFFSET(FJumpTask, SpeedZ, 152);
CHECK_OFFSET(FJumpTask, Speed, 156);
CHECK_OFFSET(FJumpTask, TotalTime, 160);
CHECK_OFFSET(FJumpTask, Time, 164);
CHECK_OFFSET(FJumpTask, Direction, 168);
CHECK_OFFSET(FDoorTask, Door, 128);
CHECK_OFFSET(FDoorTask, Time, 136);
CHECK_OFFSET(FDoorTask, bOpened, 140);
CHECK_OFFSET(FDoorTask, Knocks, 144);
CHECK_OFFSET(FDoorTask, bKnocked, 148);
CHECK_OFFSET(FElevatorTask, Target, 124);
CHECK_OFFSET(FElevatorTask, From, 136);
CHECK_OFFSET(FElevatorTask, OutDoors, 152);
CHECK_OFFSET(FElevatorTask, Elevator, 160);
CHECK_OFFSET(FAttackTask, State, 120);
CHECK_OFFSET(FAttackTask, PlanTime, 124);
CHECK_OFFSET(FAttackTask, LostTime, 128);
CHECK_OFFSET(FAttackTask, ThrowTime, 132);
CHECK_OFFSET(FHuntTask, Count, 120);
CHECK_OFFSET(FHuntTask, MaxCount, 124);
CHECK_OFFSET(FHuntTask, State, 128);
CHECK_OFFSET(FReactionTask, Door, 128);
CHECK_OFFSET(FReactionTask, Window, 136);
CHECK_OFFSET(FReactionTask, Places, 144);
CHECK_OFFSET(FReactionTask, OtherSide, 160);
CHECK_OFFSET(FReactionTask, OtherYaw, 172);
CHECK_OFFSET(FReactionTask, bOtherSide, 176);
CHECK_OFFSET(FPatrulTask, Places, 128);
CHECK_OFFSET(FPatrulTask, Group, 144);
CHECK_OFFSET(FPatrulTask, GroupCount, 160);
CHECK_OFFSET(FPatrulTask, MaxGroups, 164);
CHECK_OFFSET(FPerambulationTask, Places, 128);
CHECK_OFFSET(FAppleTask, Table, 128);
CHECK_OFFSET(FAppleTask, Chair, 136);
CHECK_OFFSET(FAppleTask, Apple, 144);
CHECK_OFFSET(FTostTask, Table, 128);
CHECK_OFFSET(FTostTask, Toaster, 136);
CHECK_OFFSET(FTostTask, Chair, 144);
CHECK_OFFSET(FTostTask, Bread, 152);
CHECK_OFFSET(FTostTask, Loaf, 160);
CHECK_OFFSET(FRadioTask, Radio, 128);
CHECK_OFFSET(FRadioTask, Chair, 136);
CHECK_OFFSET(FRadioTask, Time, 144);
CHECK_OFFSET(FFlowersTask, WateringCan, 128);
CHECK_OFFSET(FFlowersTask, Flowers, 136);
CHECK_OFFSET(FFloorTask, Bucket, 128);
CHECK_OFFSET(FFloorTask, Mop, 136);
CHECK_OFFSET(FFloorTask, Location, 144);
CHECK_OFFSET(FFloorTask, MovesLeft, 156);
CHECK_OFFSET(FFloorTask, bMopped, 160);
CHECK_OFFSET(FBedTask, TV, 128);
CHECK_OFFSET(FBedTask, Bed, 136);
CHECK_OFFSET(FBedTask, RandomTime, 144);
CHECK_OFFSET(FBedTask, RandomLeft, 152);
CHECK_OFFSET(FBedTask, SitTime, 168);
CHECK_OFFSET(FJerksTask, Time, 124);
CHECK_OFFSET(FJerksTask, Location, 128);

// Rounds, scenarios, music, school and menus
CHECK_SIZE(FGestEvent, 20);
CHECK_SIZE(FGestButton, 48);
CHECK_SIZE(FRifleStandItem, 24);
CHECK_SIZE(FTubeReturn, 32);
CHECK_SIZE(FTubeAward, 24);
CHECK_SIZE(FHudWidget, 96);
CHECK_SIZE(FHudImage, 120);
CHECK_SIZE(FHudText, 120);
CHECK_SIZE(FHudButton, 176);
CHECK_SIZE(FHudPage, 120);
CHECK_SIZE(FHudPages, 24);
CHECK_SIZE(FHudMenuPage, 200);
CHECK_SIZE(FHudSettingsPage, 184);
CHECK_SIZE(FHudInventoryPage, 200);
CHECK_SIZE(FFindHumanInDreamTask, 160);
CHECK_OFFSET(AHelloNeighborRebornGameMode, Human, 1104);
CHECK_OFFSET(AHelloNeighborRebornGameMode, DreamState, 1112);
CHECK_OFFSET(AHelloNeighborRebornGameMode, RoundCount, 1116);
CHECK_OFFSET(AHelloNeighborRebornGameMode, Time, 1120);
CHECK_OFFSET(AHelloNeighborRebornGameMode, bCanAutoRound, 1124);
CHECK_OFFSET(AScenario, Human, 848);
CHECK_OFFSET(AScenario, Sosed, 856);
CHECK_OFFSET(AScenario1, State, 960);
CHECK_OFFSET(AScenario1, bSwitched, 964);
CHECK_OFFSET(AScenario1, bHouseViewed, 965);
CHECK_OFFSET(AScenario1, bMoved, 966);
CHECK_OFFSET(AScenario1, Blend, 968);
CHECK_OFFSET(AScenario1, Bed, 976);
CHECK_OFFSET(AScenario1, Binocular, 984);
CHECK_OFFSET(AScenario1, Paper, 1016);
CHECK_OFFSET(AScenarioDream1, State, 880);
CHECK_OFFSET(AScenarioEnding, State, 880);
CHECK_OFFSET(AScenarioEnding, Blend, 884);
CHECK_OFFSET(AScenarioEnding, FromLocation, 888);
CHECK_OFFSET(AScenarioEnding, ToLocation, 900);
CHECK_OFFSET(AScenarioEnding, FromRotation, 912);
CHECK_OFFSET(AScenarioEnding, ToRotation, 924);
CHECK_OFFSET(ATasksPaper, Done, 896);
CHECK_OFFSET(AMusic, Place, 920);
CHECK_OFFSET(AMusic, Type, 924);
CHECK_OFFSET(AMusic, Fade, 928);
CHECK_OFFSET(AMusic, Sosed, 936);
CHECK_OFFSET(AMusic, Human, 944);
CHECK_OFFSET(AMusic, LastWeather, 952);
CHECK_OFFSET(AMusic, Weather, 960);
CHECK_OFFSET(AMusic, Pending, 968);
CHECK_OFFSET(AGestMgr, Buttons, 840);
CHECK_OFFSET(FGestButton, DownPosition, 4);
CHECK_OFFSET(FGestButton, Pressed, 16);
CHECK_OFFSET(FGestButton, Released, 24);
CHECK_OFFSET(FGestButton, Moved, 32);
CHECK_OFFSET(FGestButton, Clicked, 40);
CHECK_OFFSET(AGameplayHUD, Pictures, 1096);
CHECK_OFFSET(AGameplayHUD, InventoryPage, 1104);
CHECK_OFFSET(AGameplayHUD, Cross, 1112);
CHECK_OFFSET(AMainmenuHUD, Pages, 1104);
CHECK_OFFSET(ARifle, bUsed, 1080);
CHECK_OFFSET(ARifle, Bullets, 1088);
CHECK_OFFSET(ARifle, Human, 1104);
CHECK_OFFSET(ARifle, bShotKey, 1112);
CHECK_OFFSET(ARifle, bLeaveKey, 1113);
CHECK_OFFSET(ARifle, Stand, 1120);
CHECK_OFFSET(ARifle, OldLocation, 1128);
CHECK_OFFSET(ARifle, ShotTime, 1140);
CHECK_OFFSET(ARifleStand, Items, 1048);
CHECK_OFFSET(FRifleStandItem, State, 8);
CHECK_OFFSET(FRifleStandItem, Count, 12);
CHECK_OFFSET(FRifleStandItem, Time, 16);
CHECK_OFFSET(ARifleButton, State, 1192);
CHECK_OFFSET(ARifleButton, Time, 1196);
CHECK_OFFSET(ARifleButton, SpawnIndex, 1200);
CHECK_OFFSET(ARifleButton, Round, 1204);
CHECK_OFFSET(ARifleButton, Cockshots, 1208);
CHECK_OFFSET(ARifleButton, Scoreboard, 1224);
CHECK_OFFSET(ARifleScoreboard, Score, 1056);
CHECK_OFFSET(ACockshot, State, 1072);
CHECK_OFFSET(ACockshot, Zone, 1076);
CHECK_OFFSET(ACockshot, Height, 1104);
CHECK_OFFSET(ACockshot, Blend, 1108);
CHECK_OFFSET(ACockshot, StayTime, 1112);
CHECK_OFFSET(ACockshot, StayIndex, 1116);
CHECK_OFFSET(ACockshot, FromLocation, 1120);
CHECK_OFFSET(ACockshot, FromRotation, 1132);
CHECK_OFFSET(ACockshot, Button, 1144);
CHECK_OFFSET(ARifleTube, Returns, 1056);
CHECK_OFFSET(ARifleTube, Awards, 1072);
CHECK_OFFSET(ARifleTube, CheckTime, 1088);
CHECK_OFFSET(FTubeReturn, Scale, 4);
CHECK_OFFSET(FTubeReturn, Item, 16);
CHECK_OFFSET(FTubeReturn, Time, 24);
CHECK_OFFSET(FTubeAward, Item, 8);
CHECK_OFFSET(FTubeAward, Time, 16);
CHECK_OFFSET(ASchoolBoard, Unknown_470, 1136);
CHECK_OFFSET(ASchoolBoard, Time, 1140);
CHECK_OFFSET(ASchoolBoard, Human, 1144);
CHECK_OFFSET(ASchoolBoard, Papers, 1152);
CHECK_OFFSET(ASchoolBoard, DummyTime, 1168);
CHECK_OFFSET(ASchoolBoard, bDummy, 1172);
CHECK_OFFSET(FHudWidget, Alpha, 8);
CHECK_OFFSET(FHudWidget, Position, 12);
CHECK_OFFSET(FHudWidget, Scale, 20);
CHECK_OFFSET(FHudWidget, Children, 32);
CHECK_OFFSET(FHudWidget, Parent, 48);
CHECK_OFFSET(FHudWidget, FixedMin, 56);
CHECK_OFFSET(FHudWidget, FixedMax, 64);
CHECK_OFFSET(FHudWidget, Color, 72);
CHECK_OFFSET(FHudWidget, Rotation, 88);
CHECK_OFFSET(FHudWidget, bFixedSize, 92);
CHECK_OFFSET(FHudWidget, bVisible, 93);
CHECK_OFFSET(FHudWidget, bTick, 94);
CHECK_OFFSET(FHudWidget, bDeleteWithParent, 95);
CHECK_OFFSET(FHudImage, Texture, 96);
CHECK_OFFSET(FHudImage, Size, 104);
CHECK_OFFSET(FHudImage, Offset, 112);
CHECK_OFFSET(FHudText, Font, 96);
CHECK_OFFSET(FHudText, Text, 104);
CHECK_OFFSET(FHudButton, State, 96);
CHECK_OFFSET(FHudButton, Image, 104);
CHECK_OFFSET(FHudButton, Text, 112);
CHECK_OFFSET(FHudButton, IdleTexture, 120);
CHECK_OFFSET(FHudButton, PressedTexture, 128);
CHECK_OFFSET(FHudButton, IdleColor, 144);
CHECK_OFFSET(FHudButton, PressedColor, 160);
CHECK_OFFSET(FHudPage, Pages, 104);
CHECK_OFFSET(FHudPage, bRemove, 112);
CHECK_OFFSET(FHudPage, bOnlyPage, 117);
CHECK_OFFSET(FHudPages, World, 16);
CHECK_OFFSET(FHudMenuPage, Action, 120);
CHECK_OFFSET(FHudMenuPage, bInGame, 124);
CHECK_OFFSET(FHudMenuPage, NormalFont, 128);
CHECK_OFFSET(FHudMenuPage, SmallFont, 136);
CHECK_OFFSET(FHudMenuPage, Buttons, 144);
CHECK_OFFSET(FHudMenuPage, NewGameButton, 160);
CHECK_OFFSET(FHudMenuPage, LoadButton, 168);
CHECK_OFFSET(FHudMenuPage, ResumeButton, 176);
CHECK_OFFSET(FHudMenuPage, ExitButton, 184);
CHECK_OFFSET(FHudMenuPage, SettingsButton, 192);
CHECK_OFFSET(FHudSettingsPage, bInGame, 120);
CHECK_OFFSET(FHudSettingsPage, Buttons, 128);
CHECK_OFFSET(FHudSettingsPage, ResolutionButton, 144);
CHECK_OFFSET(FHudSettingsPage, FullscreenButton, 152);
CHECK_OFFSET(FHudSettingsPage, BackButton, 160);
CHECK_OFFSET(FHudSettingsPage, QualityButton, 168);
CHECK_OFFSET(FHudSettingsPage, Note, 176);
CHECK_OFFSET(FHudInventoryPage, Inventory, 96);
CHECK_OFFSET(FHudInventoryPage, Items, 104);
CHECK_OFFSET(FHudInventoryPage, Back, 120);
CHECK_OFFSET(FHudInventoryPage, Slots, 128);
CHECK_OFFSET(FHudInventoryPage, Icons, 160);
CHECK_OFFSET(FHudInventoryPage, GrowSlot, 192);
CHECK_OFFSET(FHudInventoryPage, GrowState, 196);
CHECK_OFFSET(FFindHumanInDreamTask, State, 120);
CHECK_OFFSET(FFindHumanInDreamTask, Time, 124);
CHECK_OFFSET(FFindHumanInDreamTask, bAttacked, 128);
CHECK_OFFSET(FFindHumanInDreamTask, Items, 136);
CHECK_OFFSET(FFindHumanInDreamTask, HandItem, 152);
static_assert(sizeof(FBananaSlip) == 32, "Size of FBananaSlip differs from Alpha 1");

#endif
