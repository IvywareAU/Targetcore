// Copyright © 2026 Khrustal & Mann
//              MELBOURNE, VICTORIA, AUSTRALIA, 3000
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
// implied. See the License for the specific language governing
// permissions and limitations under the License.
//
//
//  log_reference.cpp - writes MsgexceptionLog files and compares them with the
//  ones 3.18.0 wrote
//
//      log_reference <output folder> [<reference folder>]
//
//  NOTES: The log is narrow text. It is converted with the code page of
//         the THREAD's locale, so the same Cyrillic message is readable under a
//         Russian locale and "?" under US English. 3.18.0 did it with CString,
//         and P2PString has to write the same two files
//       : MsgexceptionLog names its file after the local AppData folder and the
//         current second, and does not create the folder. This does, under a
//         name of its own, and copies the file out
//       : Exit codes as for reference_files.cpp in Msgcore
#include "stdafx.h"

#include "TargetcoreLog.h"
#include "../Msgcore/tests/baseline/baseline_files.h"

#include <filesystem>

#ifdef _WIN32
CWinApp theApp;
#endif

namespace fs = std::filesystem;

//  "Privet, mir", "Imya", "Znachenie" in Cyrillic, and text outside code page 1251
static const wchar_t kHello[] = L"\u041F\u0440\u0438\u0432\u0435\u0442, \u043C\u0438\u0440";
static const wchar_t kName[]  = L"\u0418\u043C\u044F";
static const wchar_t kValue[] = L"\u0417\u043D\u0430\u0447\u0435\u043D\u0438\u0435";
static const wchar_t kMixed[] = L"A\u20AC\u00DF\u0451\u0401z";

static fs::path
LocalAppData ( )
{
    WCHAR *pwsz = nullptr;
    if ( FAILED ( SHGetKnownFolderPath ( FOLDERID_LocalAppData, 0, NULL, &pwsz ) ) )
    {
      printf ( "no local AppData folder\n" );
      std::exit ( 2 );
    }
    fs::path oPath ( pwsz );
    CoTaskMemFree ( pwsz );
    return oPath;
}

static void
WriteLog ( const std::string& strOut, const std::string& strRef, const char *pszName )
{
    const std::string strPrefix = std::string("MscsBaseline-") + pszName;
    const fs::path    oFolder   = LocalAppData ( ) / strPrefix;
    fs::remove_all ( oFolder );
    fs::create_directories ( oFolder / "Logs" );
    {
      MsgexceptionLog oLog ( fs::path(strPrefix).wstring().c_str() );
      oLog.Startup ( );

      P2Pevent *pEvent = P2Pevent::MakeEvent ( P2Pevent_ERROR );
      pEvent->Module ( L"Reference::%ls", kName )
            ->Message ( L"%ls: %d, %5.2f", kHello, -42, 2.5 )
            ->Message ( L"%ls", kMixed )
            ->Advice ( L"%ls\ttab", kValue )
            ->HResult ( (HRESULT)0x80070005L, kHello );
      pEvent->Cancel ( false );

      pEvent = P2Pevent::MakeEvent ( P2Pevent_WARNING );
      pEvent->Message ( L"no module" );
      pEvent->Cancel ( false );

      oLog.Breakpoint ( L"" );
      oLog.Shutdown ( );
      //  Startup registered oLog for events and Shutdown does not undo it
      P2Pevent::Register4P2Pevents ( (P2PeventSinkID)0, (P2PeventCBFnc)nullptr, 0, 0 );
    }

    //  More than one file when the second changed between two opens
    std::string strText, strPart;
    for ( const fs::directory_entry& oFile : fs::directory_iterator ( oFolder / "Logs" ) )
      if ( ReadAll ( oFile.path().string(), strPart ) )
        strText += strPart;
    const std::string strFile = std::string("targetcore-log-") + pszName + ".txt";
    WriteAll  ( strOut + "/" + strFile, strText );
    HideTimes ( strOut + "/" + strFile, "dd:dd:dd[" );
    Compare   ( strOut, strRef, strFile.c_str() );
    fs::remove_all ( oFolder );
}

int
main ( int argc, char **argv )
{
    if ( argc < 2 || argc > 3 )
    {
      printf ( "usage: log_reference <output folder> [<reference folder>]\n" );
      return 2;
    }
    const std::string strOut = argv[1], strRef = argc > 2 ? argv[2] : "";
    AssertsToStderr ( );
#ifdef _WIN32
    if ( !AfxWinInit ( ::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0 ) )
      return 2;
    const struct { const char *pszName; LANGID wLanguage; } aLocale[] =
      { { "russian", MAKELANGID(LANG_RUSSIAN, SUBLANG_DEFAULT) }
      , { "english", MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US) } };
    for ( const auto& oLocale : aLocale )
    {
      ::SetThreadLocale ( MAKELCID ( oLocale.wLanguage, SORT_DEFAULT ) );
      WriteLog ( strOut, strRef, oLocale.pszName );
    }
#else
    WriteLog ( strOut, strRef, "linux" );
#endif
    printf ( "%d file(s) differ or are missing\n", s_nBad );
    return s_nBad ? 1 : 0;
}
