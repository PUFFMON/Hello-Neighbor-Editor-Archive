HELLO NEIGHBOR ALPHA 1 - REBUILT C++ PROJECT (UE 4.10)
Stage 5 of 5: the whole game, with its maps, blueprints and content.

HOW TO START
1. Double-click HelloNeighborReborn.uproject (UE 4.10). The Gameplay map opens by itself.
   The first start is slow: the editor has to build textures and shaders.
2. Press Play. The intro starts, then the list of things to do.
Keys: WASD, Shift run, Ctrl crouch, Space jump, E action, F take, left mouse use,
right mouse put down (hold to throw), 1-4 slots.
Maps: Content/Maps/Gameplay, Mainmenu, and three water examples in WaterPlane/Maps.

This is a rebuild, not the developers' lost source files. Keep it for yourself:
the game and its content belong to its developers.

ORIGINAL, copied from the game
- HelloNeighborReborn.uproject
- Config folder

RECOVERED FROM THE ALPHA 1 EXE
- All 105 classes, 15 structs and 12 enums, with their real names
- Every property and function that the editor can see
- Most default values set in the constructors
  A 64-bit Shipping build was compared with the exe: class sizes, property
  positions, types and flags, and function flags. No differences were found.
  LayoutCheck.cpp repeats the size and position part in every Shipping build.

NEW IN STAGE 2, read from the machine code of the exe
- Player: walk, run with sway, crouch, jump, footsteps, crosshair
- Hand: take, hold, put down, throw, use. Four inventory slots
- Player side of: bear trap, cupboard, bed, banana, tomato, getting caught, new round
- Item base class: modes, physics, remembering and restoring the start state
- Flashlight, binoculars, banana, tomato

NEW IN STAGE 3, read from the machine code of the exe
- Doors, exit door, door bell, locks and keys, chair and bucket on doors, boards and nails
- Windows: panes break, boards, ways through for the neighbor
- Cabinets, cupboards, beds
- Electricity: generator, switch, socket, plug, bulb, TV and remote, machines
  (AMechanic), elevator with its doors and call buttons
- Camera and camera monitor, alarm clock, radio, telephone
- Bear trap, shovel, grave, bell, drill and wall, nail puller, lawnmower, board magnet
- Water, ice and the shark
- Remembering, restoring and writing the state of all these items

NEW IN STAGE 4, read from the machine code of the exe
- The neighbor (ASosed, folder Gameplay/Sosed/Tasks). He runs small tasks on top of
  each other: Idle, Hunt or Attack at the bottom, then for example Move, then Door.
- Idle: apple, toast, bath, sleep, rest, mop the floor, water flowers, TV, radio, exercise
- He hears sounds, sees the player and changed items, puts items back, gets suspicious
- Hunt: patrols, walks around, checks cupboards and beds, waits in ambush
- Attack: runs at you, throws tomatoes and bear traps, finds you in a cupboard or bed
  you just went into, catches you
- On his way: opens and closes doors, breaks doors that a chair blocks, jumps through
  windows and breaks them, uses elevators, finds the switch of a closed gate
- He steps into your bear traps and slips on banana peels
- Traps (ATraps): remembers where you walk. For every new round it sets chairs,
  buckets, window boards, bear traps, cameras and barricades at the places you use most
- Also fixed from stage 3: every item, not only five kinds, now tells ATraps when it
  is gone

NEW IN STAGE 5, code read from the machine code of the exe
- Rounds, the two dreams, the first day with its list, the ending, saving and loading
- HUD and main menu, music, weather, ambience, shooting range, school board

NEW IN STAGE 5, content converted from the game files (2,323 assets and 5 maps)
- Meshes, textures, sounds and animations: unpacked from the game. They already went
  through the game's compression once, so they are not the developers' source files.
- Materials: the original node graphs were still in the game. Only the positions of
  the nodes were lost.
- 225 blueprints: the game only has compiled scripts. I rebuilt the graphs from them and
  compiled them again: 223 have exactly the same scripts and values as the game. In the
  other two only automatic names and numbers differ. The layout of the graphs,
  comments and the names of some local things are not original.
- Maps: every saved value of every object was compared with the game. The only
  differences are the new collision objects of the landscape and editor-only data.
  Level script, cutscenes, foliage, landscape and lightmaps are included.
MY OWN CHOICES OR GUESSES
- Comments, code layout and property categories
- Which folder some classes are in. Part of the folders is known from the Alpha 2
  exe; the rest is a guess.
- Members called Unknown_... are real, but their names are not in the exe.
- Names of all C++ members the editor does not show. Their positions are checked.
- Two things differ from the exe on purpose: it does not crash without a post
  process volume or inventory widget, and the unused old wheel inventory is left out.

- Small extra checks for empty references, where the exe would crash. The neighbor's
  tasks also notice when their item was destroyed or the level has no navigation.
- The ending hides the player. The exe deletes him while other things still use him.
- Two animations (neighbour_lowpoly_Anim_rig_sit and ..._WindowJump) had no skeleton in
  the game files. I gave them the neighbor's skeleton.
- While playing in the editor, the crosshair uses the size of the play window.
ORIGINAL BUGS THAT WERE KEPT (there are comments in the code)
- The elevator door does not remove its path for the neighbor when it closes.
- A bullet switches the power, but the handle of the switch does not move.
- A banana peel has no distance check: run anywhere in the level and you slip.
- Jumps in a bear trap are never forgotten after four seconds.

- "How he last saw an item" starts empty, so almost every loose item looks changed to
  him the first time. After about 20 of those he starts to hunt.
- At a changed door or window he keeps looking around until something else happens.
  The code that should send him to the other side is there but never runs.
- Once you hid in a bed or cupboard, the game never forgets which one. If he checks it
  later, you are caught, wherever you are.
- As long as a banana peel lies in the level he slips again and again, at any distance.
- He counts traps wrong, so a round gets fewer than the limit of 20 bear traps or 15
  cameras.
- With nothing to do he would walk to the first point light. A developer leftover.

GOOD TO KNOW
- When the project opens, the editor lists six "Failed import for SKEL_..." messages (buttons,
  sky, rifle light). They can be ignored: the editor makes these helper classes itself.
- Do not rebuild the lighting if you want to keep the original look: the lightmaps of the
  game are in the map, and Build Lighting replaces them.
- The rifle (RifleRange/BP_Rifle) and the targets are not placed in the original map.
- The original map has no Important or Barricade points. Cameras appear only where your
  own paths cross, and barricades never.
- The old inventory page with four slots is in the code, but the game never shows it.

TESTED ON THE REAL MAP, by a script that ran the game
- Intro, list of things to do, electricity, bed, next round
- The neighbor's daily life, his attack, getting caught, traps and cameras
- Rifle, elevator, both dreams, ending, main menu
- Opening the project in the editor, and pressing Play twice up to the list of things to do
NOT TESTED
- Nobody listened to the sounds and music in the rebuilt game.
- A full game from start to end with mouse and keyboard
- Every single blueprint and material next to the original game