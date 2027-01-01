HELLO NEIGHBOR ALPHA 4 - UE 4.15 REBUILD
Stage 1 finished 2026-12-27: project and C++. Stage 2 finished 2026-12-27: assets.
Stage 3 finished 2026-12-28: blueprints and menus. Stage 4 finished 2026-12-28: maps and cutscenes. All 4 stages are done.

Open HelloNeighborReborn.uproject with Unreal Engine 4.15. To rebuild the code you need Visual Studio 2015 (v140) tools.
The editor opens Main_Level (the neighbor's house), which needs about 4 GB of memory. Press Play to start the game.
To start over, use New Game in the pause menu (Escape), or delete Saved\tmp.hnb in this folder.

WHAT IS HERE
- All 174 classes, 24 structs and 33 enums that the game's program lists, with 235 functions and 530 class and struct variables.
- The code inside the functions, written again from the game's program. The dev kit, the fan-made Alpha 3 code and the 32bittest
  rebuild were used as guides, and the Alpha 4 program always decided. It is a reconstruction and not the original source.
- Settings from the game.

LEFT OUT OR CHANGED ON PURPOSE
- Google Analytics: a stand-in, nothing is sent.
- Categories, comments and tooltips in the editor are guesses, because the finished game does not store them.

HOW IT WAS CHECKED
- Structure: names, order, types and flags of all classes, structs, enums, variables and functions against the game: 0 differences.
- Code: my own Shipping build was compared with the game's program, function by function (1143 functions). A script found no
  meaningful difference in 821. Nearly all of the clear differences in the other 322 were read by hand. The rest looks like a
  different order of the same work, but not every one was read. 47 more, mostly tiny, could not be paired this way.
- Compiles and links for the editor and for Shipping, and the editor opens the project.
- 91 of 93 object classes were put in a test room one by one, saved, loaded, used, refreshed and removed without a crash.
  Not covered: Electric (a base class that cannot be placed) and Bulb (needs its blueprint, from stage 3).
- 32 play tests in the test room with stand-in shapes, with screenshots: walk, sprint, jump, crouch, pick up, 4 item slots,
  throw, put down, save and load, being caught, rifle, and starting the neighbor's 10 daily tasks.

NOT TESTED IN STAGE 1 (stage 4 below lists what was tested later)
- The neighbor walking and chasing (needs a map with walkable areas), doors, windows and their glass with real models,
  cutscenes, menus and puzzles.
- Whether save files from the real game load here.

STAGE 2: ASSETS
- 4,589 files: models, textures, sounds, materials, skeletons, animations, particles, fonts. One for every such file in the game.
  The 9 small animation event blueprints (Sosed/AnimNotify) that the animations need belong to stage 3.
- About 4,000 are editable originals from the official dev kit and the Alpha 3 project, used as they were.
  81 more were saved back from a newer Unreal version, and in about 150 some settings or materials were set to the Alpha 4 values.
- 437 did not match Alpha 4 and were rebuilt from the game's own copies: 146 textures, 121 material instances, 77 models,
  60 animations and 33 others. A rebuilt file has the game's look, shape and movement, but not the original import source.

HOW IT WAS CHECKED
- All files were cooked with UE 4.15, starting from an empty cache, and compared with the game's files.
  3,773 of 4,589 are the same byte for byte or differ only in the file header. The other 816 were checked more closely:
- Textures differ by less than 0.5 of 255 on average (395 files, most of them by a few bytes).
- 177 models and 135 animations: same shape and movement within 0.05 units, stored in slightly different bytes.
- Materials: every compiled shader is the same as the game's in all 89 that differed. All 817 models use the game's materials.
- The remaining 20 differ in random ids, the order of names or a few single bytes.
- Every texture was compared by its pixels, every model by shape, detail levels, shadows, collision and materials, and every
  animation by the position and rotation of its bones, where the bytes were not the same.
- 85 models and characters and 14 neighbor animations were looked at in test rooms in the engine. The other files were not
  looked at by eye. Sounds were compared as data and not listened to.

KNOWN DIFFERENCES
- Some materials point at textures that do not exist in the game either (old road dents, for example). The editor warns about them.
- Names of nodes, comments and unused nodes in materials cannot be recovered.

STAGE 3: BLUEPRINTS AND MENUS
- 432 files: 396 blueprints, 31 menus and other widgets, 5 animation blueprints. One for every such file in the game.
- 425 started from an editable original (Alpha 3 Remastered and other Mod Kit files, the 32bittest rebuild, the Alpha 3 project).
  Newer ones were saved back to 4.15. Everything that differed from Alpha 4 (code, parts, values) was made again from the
  game's own files. Those graphs do the same, but the layout of the nodes and any comments are not the original ones.
- 4 had no original at all: BP_Box_physics, BP_GravityBox, BP_Neighbor_cam and NewBlueprint. 3 more were made new from the game's files,
  because their originals could not be opened in 4.15: BP_DummySupermarket, BP_Fridge and BP_Fridge_apartments.

HOW IT WAS CHECKED
- All cooked with UE 4.15 (0 errors) and compared with the game in two ways: piece by piece (parts, variables, values), and by
  following what the code does step by step. 
  318 files are the same in every piece. In the other 114 only the order in memory, random ids or list order differ.
  All functions do the same steps with the same values (8,534 steps compared). The only thing missing is an empty event
  graph in the unused NewBlueprint.
- 382 object blueprints were put in a test room with the player and all ran. All 31 menus were opened and looked at.
- 22 play tests with the real player blueprint, real items and real animations, with pictures: walk, sprint, jump, crouch,
  pick up 4 items, item slots, throw, put down, rifle, the neighbor standing, and throwing an alarm clock through a window
  (the glass breaks into pieces).
- The pause menu was used with the keyboard: moving, settings, controls, graphics, new game question, back.

KNOWN DIFFERENCES
- Random ids and the order of some lists (animations of two widgets, two input keys of the train, start values of two functions).
- C++: one safety check was added in Bulb.cpp. Four unfinished light bulbs (BP_BulbPoint2, BP_BulbMaterial,
  BP_Bulb_flickering_Spot2, BP_Bulb_DL_flickering_Spot) have no light in the game either and would crash it when placed.

NOT TESTED IN STAGE 3 (stage 4 below lists what was tested later)
- The neighbor walking and chasing, doors, puzzles, trains and hunters in their real places, cutscenes, sounds: they need the maps.
- The menu buttons that start a new game, continue, or save and quit.

STAGE 4: MAPS AND CUTSCENES
- 63 files: 19 maps with their lighting, and 33 cutscenes. Every file the game has is now here (5,084).
- Rebuilt from the game's own maps: every object, position, setting, light, and the baked lighting itself.

HOW IT WAS CHECKED
- A clean copy of this project was cooked from the start with UE 4.15: 0 errors, and exactly the same list of files as the game.
- All 20,870 map objects were compared with the game's. The rest that differs is storage order, tiny rounding and fog tables.
- Baked lighting: average colour difference 0.03 of 255 or less. A few single pixels differ more, because it had to be packed again.
- All 33 cutscenes compared track by track.
- 15 maps were started on their own, and the 4 time of day maps inside Main_Level, with pictures.
- Play tests with pictures: intro, golden apple, school exit and ending cutscenes; morning, day, evening and night; walk, sprint, jump,
  crouch; pick up, slots, throw; a door opening and closing; breaking window glass; the rifle; the neighbor walking around,
  seeing the player, attacking and catching; the way into the school, the darkness room and the basement; the way out of the school;
  the swing in the darkness room; pause menu, save and quit, load (the item in the hand is still there), new game.
- Pressing Play in the editor twice in a row.
- A finished game (.exe) was built from the clean copy. It started without the editor and played the intro for about a minute of game time.

FIXED IN STAGE 4
- The neighbor ignored the player when the game ran from the editor. When the editor cleaned up an old copy of the player, the code forgot
  the real one. Human.cpp and Sosed.cpp now check first. The game's own program does not seem to have this check.

KNOWN DIFFERENCES
- The game's golden apple cutscene has no sound and fade track, and the school exit and loop have no movement of the dummy. They were lost
  by an engine bug when the game was made. They are here, but switched off to match the game.
  To turn one on: open the cutscene, right-click the section and tick Active.
- Two cutscenes that nothing uses (trailer_6 and SketchLevelSequence) do not have some leftover double tracks.
- Red text "LIGHTING NEEDS TO BE REBUILT" can show in the editor. It comes from the original maps. Do not rebuild the lighting:
  that would replace the original lighting.
- Two passages in the house lead to a factory and a supermarket. Those two maps do not exist in the game either.
- The Start map only shows two plain name cards. It is unfinished in the game too, which starts in Main_Level.

NOT TESTED
- Playing the whole game from start to end, and most puzzles, trains, traps, cameras and hunters in their places.
- What happens deeper inside the school, darkness room and basement.
- Sounds were not listened to. Save files from the real game were not tried.

FIXED AFTER STAGE 4 (2026-12-28)
- Keys: a normal key now stays in your hand after it opens a lock. Only a one-time lockpick is used up.
- Keyholes: the view now goes to the keyhole. Before, it turned away to the floor.
  The same mistake was in the view limits in the cupboard, the fear shake and the shark, so those changed too.
- The files from before this fix are in HelloNeighborAlpha4_RebuildTools\before_key_fix
- Some doors swing towards you. If you stand right against one, it bumps into you and shuts again. Step back.
