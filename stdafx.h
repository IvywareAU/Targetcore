// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently, but
// are changed infrequently
//

#pragma once

#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers
// Windows Header Files:
//#include <windows.h>

#ifdef _WIN32
//  The Windows platform floor. This must stay the first Windows-facing include
//  in the PCH, or the floor lands after a Windows header has already fixed the
//  platform.
#include "targetver.h"

// TODO: Added by LJM to minimise compiler warning
#pragma warning(disable:4251)
//  Two more that afx.h turned off: an exported class with a base that is not, and a
//  static function that nothing calls
#pragma warning(disable:4275 4505)
//  A class object passed through "...", as in Format ( L"%s", str ). CString was one
//  pointer and survived it. P2PString does not: write (LPCWSTR)str.
#pragma warning(error:4840)
#ifndef _DEBUG
//  A local that only an ASSERT reads. afx.h turned this off in Release too
#pragma warning(disable:4189)
#endif

//  WinSock2.h has to come before windows.h, which otherwise brings in the old
//  winsock.h
#include <WinSock2.h>
#include <windows.h>
#include <ole2.h>
#include <comdef.h>
#endif // _WIN32

// Linux port: the Win32 socket/IOCP/file surface is routed through the platform
// shim layer. On _WIN32 platform.h is pure pass-through (WinSock2/ws2tcpip/mswsock/
// windows), so the Windows build is unchanged.
//
// The shim layer lives in the Msgcore repository, at Msgcore/Platform/. It was its
// own repository until 2026-09-03; that one is retired, and this is the only copy.
// Reaching it through Msgcore rather than keeping a copy here is deliberate: two
// physical p2ptypes.h on one include path is what ended the previous vendored
// arrangement, and Targetcore already depends on Msgcore for everything else.
//
// "Platform/..." resolves through the Msgcore directory on the include path, the same
// one the Msgcore headers come through: Targetcore(2026).vcxproj carries ..\Msgcore in
// AdditionalIncludeDirectories in all eight configurations, and CMakeLists.txt adds
// MSGCORE_SOURCE_DIR. It was "../Msgcore/Platform/...", relative to THIS file, until the
// standalone build: a package build has the Msgcore source somewhere else.
//
// p2psvc.h is the one shim header Msgcore never pulls: platform.h does not include it,
// and it arrives only through P2PeerService.h's #include <WinSvc.h>, which on Linux
// resolves through the generated win-compat/ forwarder. It lives with the rest of the
// layer rather than in a Targetcore-local platform directory, because splitting it out
// would put its own #include "p2ptypes.h" on the far side of a repository boundary and
// would need gen_wincompat.sh to emit forwarders into two trees.
#include "Platform/platform.h"

#ifndef _WIN32
#include "Platform/mfcshim.h"   // CObject and ASSERT on Linux
#endif // _WIN32

// TODO: reference additional headers your program requires here
#define _CRT_RAND_S
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <map>
#include <list>
#include <vector>
#ifdef _WIN32
#include <xstring>                     // Added for VS2019 - preceedes <string> (MSVC only)
#endif
#include <string>
#include <iostream>
