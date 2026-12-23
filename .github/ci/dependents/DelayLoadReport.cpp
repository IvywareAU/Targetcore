// Stand-in for vsutils\DelayLoadReport.cpp, which is not published: it names the
// DLL or the entry point that a delay-loaded import could not find
#include <windows.h>
#include <delayimp.h>
#include <stdio.h>

static FARPROC WINAPI ReportDelayLoad ( unsigned uNotify, PDelayLoadInfo pInfo )
{
    if ( uNotify == dliFailLoadLib )
      fprintf ( stderr, "delay load: %s was not found, error %lu\n", pInfo->szDll, pInfo->dwLastError );
    else if ( uNotify == dliFailGetProc && pInfo->dlp.fImportByName )
      fprintf ( stderr, "delay load: %s has no %s\n", pInfo->szDll, pInfo->dlp.szProcName );
    return NULL;
}

extern "C" const PfnDliHook __pfnDliFailureHook2 = ReportDelayLoad;
