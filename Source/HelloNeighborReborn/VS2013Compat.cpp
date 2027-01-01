// Not part of the original game: lets this module be compiled with Visual Studio 2013 against the UE 4.12 engine
// binaries, which were built with Visual Studio 2015. The two compilers encode an empty template parameter pack
// differently ("$$$V" in 2013, "$$V" in 2015), so the linker is told which engine symbol each such name means.
// The list is generated from the link errors by Tools/build_a2.ps1 in the decompile folder.

#include "HelloNeighborReborn.h"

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
