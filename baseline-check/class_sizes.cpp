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
//  class_sizes.cpp - prints sizeof every class Targetcore exports
//  NOTES: The twin of tests/baseline/class_sizes.cpp in Msgcore, which says
//         why a class size needs a check of its own
#include "stdafx.h"

#include "P2Peer.h"
#include "P2Pwin32.h"
#include "P2PeerCon.h"
#include "P2PeerCon232.h"
#include "P2PeerConDmx.h"
#include "P2PeerConPipe.h"
#include "P2PeerConShm.h"
#include "P2PeerConWsa.h"
#include "P2PeerEvents.h"
#include "P2PeerExplorer.h"
#include "P2PeerHub.h"
#include "P2PeerMsg.h"
#include "P2PeerMsgQue.h"
#include "P2PeerService.h"
#include "P2PeerTarget.h"
#include "P2Peerio.h"
#include "P2PeerioBSTR.h"
#include "P2PeerioDmx.h"
#include "P2PeerioGcm.h"
#include "P2PeerioShm.h"
#include "TargetcoreLog.h"

#include <cstdio>

#define SIZE_OF(c) printf ( "%s %u\n", #c, (unsigned)sizeof(c) )

int
main ( )
{
    SIZE_OF(MsgexceptionLog);
    SIZE_OF(P2Paddr);
    SIZE_OF(P2Padomain);
    SIZE_OF(P2PeerCon);
    SIZE_OF(P2PeerCon232);
    SIZE_OF(P2PeerConDmx);
    SIZE_OF(P2PeerConPipe);
    SIZE_OF(P2PeerConPlc);
    SIZE_OF(P2PeerConShm);
    SIZE_OF(P2PeerConWsa);
    SIZE_OF(P2PeerEvents);
    SIZE_OF(P2PeerExplorer);
    SIZE_OF(P2PeerHub);
    SIZE_OF(P2PeerMsg);
    SIZE_OF(P2PeerMsgQue);
    SIZE_OF(P2PeerService);
    SIZE_OF(P2PeerTarget);
    SIZE_OF(P2Peerio);
    SIZE_OF(P2PeerioBSTR);
    SIZE_OF(P2PeerioDmx);
    SIZE_OF(P2PeerioGcm);
    SIZE_OF(P2PeerioShm);
    SIZE_OF(SafeP2PeerCon);
    return 0;
}
