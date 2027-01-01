// Not part of the original game: lets this module be compiled with Visual Studio 2013 against the UE 4.12 engine
// binaries, which were built with Visual Studio 2015 (see the file of the same name in the game module).
// The list is generated from the link errors by Tools/build_a2.ps1 in the decompile folder.

#include "HelloNeighborRebornTools.h"

#if defined(_MSC_VER) && _MSC_VER < 1900

#define HN_ALIAS(Vs2013Name, Vs2015Name) __pragma(comment(linker, "/alternatename:" Vs2013Name "=" Vs2015Name))

HN_ALIAS("__imp_?GetObjectArrayForDebugVisualizersDelegate@FCoreDelegates@@SAAEAV?$TBaseDelegate@PEAVFFixedUObjectArray@@$$$V@@XZ",
	"__imp_?GetObjectArrayForDebugVisualizersDelegate@FCoreDelegates@@SAAEAV?$TBaseDelegate@PEAVFFixedUObjectArray@@$$V@@XZ")
HN_ALIAS("?SetPause@AGameMode@@UEAA_NPEAVAPlayerController@@V?$TBaseDelegate@_N$$$V@@@Z",
	"?SetPause@AGameMode@@UEAA_NPEAVAPlayerController@@V?$TBaseDelegate@_N$$V@@@Z")
HN_ALIAS("__imp_?PostGarbageCollect@FCoreUObjectDelegates@@2V?$TMulticastDelegate@X$$$V@@A",
	"__imp_?PostGarbageCollect@FCoreUObjectDelegates@@2V?$TMulticastDelegate@X$$V@@A")
HN_ALIAS("__imp_?PreGarbageCollect@FCoreUObjectDelegates@@2V?$TMulticastDelegate@X$$$V@@A",
	"__imp_?PreGarbageCollect@FCoreUObjectDelegates@@2V?$TMulticastDelegate@X$$V@@A")
#endif
