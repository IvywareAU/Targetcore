// Copyright © 2002-2009, 2026 Ivyware Pty Ltd, Khrustal & Mann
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
//  P2PeerCon[nection] definitions and prototypes
//  NOTES: Base class from which all P2PeerCon[nection] objects are
//         derived (P2PeerConWsa, P2PeerConPipe and P2PeerCon232 etc).
//       : FILE type object supported by derived object must be compatible
//         with IO completion ports.
//       : Collections of P2PeerCon objects are managed by P2PeerHub's
//         to implement the asynchronous P2PeerMsg exchanges.
//                      
#pragma once

#include <atomic>   // std::atomic<int> m_cRef / atomic<bool> m_bDestroy
#include <memory>   // std::shared_ptr m_pxAccepted
#include "RingQue.h" // m_oMsgQue (P2PeerMsgRing)
#include <vector>   // P2Padomain's match list, in P2Peer.h below

#include "P2Peer.h"
#include "P2Peerio.h"
#include "Msgexception.h"
class P2PeerTarget;
class P2PeerHub;
class P2PeerMsg;

//  A connection's send queue (m_oMsgQue), in priority order: was CList, then
//  std::deque (P2PeerMsgDeque); see RingQue.h for why it is a ring
typedef RingQue<P2PeerMsg*> P2PeerMsgRing;

///////////////////////////////////////////////////////////////////////
//  P2PeerCon_MAP handler result types
//  NOTES: Used to summarise map handler outcomes. P2PeerCon_MAP
//         handlers must return a result from the following
//
typedef  mapRESULT conRESULT;
const    conRESULT conTINUE   = FALSE; // Not handled continue routing
const    conRESULT conHANDLED = TRUE;  // Handled, discontinue routing
const    conRESULT conDROP    = 3;     // Handled, drop P2PeerCon object
const    conRESULT conSWAP    = 7;     // Swap processing context

//
//  P2PeerCon interface P2PeerID mapping
typedef enum
{
    P2PeerIDmap_NONE          = 0,
    P2PeerIDmap_Normal        = 2,
    P2PeerIDmap_Discontinuous = 3,
    P2PeerIDmap_STATIC        = 4,
    P2PeerIDmap_Recursive     = 5,
    P2PeerIDmap_FRACTAL       = 6,
//} P2PaddrTrans_e;
} P2PeerIDmap_e;

//
//  P2PeerCon mode
//  NOTES: P2PeerCon's are created with and maintain one of the
//         following modes for their complete life cycle
//       : Pumped P2PeerCon objects assume that the assigned 
//         mode is constant
typedef enum
{
    P2PeerCon_Unknown     = 0,
    P2PeerCon_CLIENT      = 1,         // Active  connection
    P2PeerCon_SERVICE     = 2,         // Passive service
    P2PeerCon_Accept      = 3,         // Neutral accepted
} P2PeerConMode_e;

///////////////////////////////////////////////////////////////////////
//  What a TRANSPORT can vouch for about where its frames can go
//  NOTES: A FACT, not a setting, and the distinction is the whole reason this
//         can exist at all.  SECURITY.md says RequireAuth is a hub property
//         with no per-connection override, because an accepted P2PeerCon is
//         built by AcceptSpawn from a hand-maintained list of copied fields
//         and a security SETTING living on the connection is one forgotten
//         line away from silently not applying.  That argument is about
//         policy.  This is the same shape as P2Peerio::LeavesProcess(): the
//         connection states something it knows and the hub cannot, the hub
//         still decides what to do about it, and there is no field for
//         AcceptSpawn to forget - TrustClass() is a virtual on the class
//       : ORDERED, and the order is load-bearing.  Wire is 0 and is the
//         answer for any transport that has not said otherwise; every
//         relaxation is expressed as "no worse than", so a lower value is
//         always the stricter reading and EffectiveTrust() is a min()
//       : Local is NOT Trusted.  It says no NETWORK adversary can reach this
//         link, and only that.  Another principal on the same host is A7 in
//         THREAT_MODEL.md and is answered by the endpoint's DACL and the
//         identity file's permissions, neither of which is in this enum
//       : A transport may only claim a class the KERNEL or CONSTRUCTION
//         enforces.  An intention is not a fact: a named pipe created
//         without PIPE_REJECT_REMOTE_CLIENTS is reachable over SMB from
//         another host, so P2PeerConPipe answers Local only for a pipe it
//         created with that reject (every mode but Legacy), and a policy is
//         never allowed to rely on a locality the code does not make true
typedef enum
{
    P2PeerConTrust_Wire      = 0,      // leaves the machine, or nobody can
                                       //   say it does not - the default
    P2PeerConTrust_Local     = 1,      // cannot leave the machine; kernel
    P2PeerConTrust_InProcess = 2,      // cannot leave the process; construction
} P2PeerConTrust_e;

///////////////////////////////////////////////////////////////////////
//  How long a closed CLIENT waits before it dials again, unless the
//  application sets P2PeerCon::m_uAutoRestart to something else
//  NOTES: P2PeerConPipe compares against this value to know that nobody
//         chose the delay, refer P2PeerConPipe::Restart()
//
const P2Pmsecs_t P2PeerCon_AutoRestartMs = 20000;

///////////////////////////////////////////////////////////////////////
//  P2PeerConPlc 
//  NOTES: Optimised for and targeted to self extracting lists
//         of P2PeerCon objects
//       : Manages private interactions between P2PeerHub, P2PeerCon
//         objects and the P2Pmsg pump
class Targetcore_EXT P2PeerConPlc
{
    // Constructors and destructor
    public:
        P2PeerConPlc ( );
        P2PeerConPlc ( const P2PeerConPlc& ) = delete;
      P2PeerConPlc&
        operator = ( const P2PeerConPlc& ) = delete;
      virtual
       ~P2PeerConPlc ( );
        P2PconID  m_nP2PconID;

    // Life cycle management
    public:
      UINT
        AddRef ( );
      // Gives a reference back WITHOUT the destruction Release() performs when
      // it was the last one on a connection no hub has taken.  For the flat C
      // API, whose caller keeps a connection a hub refused (Targetcore_c.cpp,
      // p2peerhub_post_con)
      void
        ReleaseKeep ( );
      // A reference for a caller that found this object in a LIST rather than
      // being handed one: false, and nothing taken, once the last Release() has
      // claimed it for deletion. Call it only while holding the lock that
      // DropP2PmsgCon() unlinks under (s_oCSectionP2PmsgHub) - that lock is
      // what keeps a claimed object's memory alive until this has looked.
      bool
        TryAddRef ( );
      UINT
        Release ( );
      UINT
        Destroy ( );
      bool
        PostDestroyState ( );

    // Troubleshooting
    public:
      virtual void
        AssertValid ( ) const;

    // Properties
    public:
      P3PmsgItem&
        GetP2Props ( );
      P2PconID
        GetP2PconID ( ) const;

    // Attributes
    protected:
      P3PmsgItem *m_pP2Props;
      // Refcount + destroy flag are touched across threads (AddRef/Release by posters and the
      // pump/teardown, AssertValid/PostDestroyState reads by the pump) - atomic to fix the
      // TSan-reported data race (Risk #3). Layout/size unchanged (4/1 bytes).
      std::atomic<int>  m_cRef;
      std::atomic<bool> m_bDestroy;

      // m_cRef's value once Release() has claimed the object for deletion. Far
      // below zero, so a stray AddRef() on a dying object still reads as dying
      // to TryAddRef() and still trips the destructor's check.
      static constexpr int kDyingRef = -0x40000000;
};

//
//  Asynchronous control signals
//  NOTES: Refer P2PeerCon::Signal() for implementation details
                                       // P2PeerCon signals
const P2PsigID P2PsigCon_CLOSE    =  1;//   On_P2PeerCon_CLOSE 
const P2PsigID P2PsigCon_MSG      =  2;//      P2PeerMsg emulation
const P2PsigID P2PsigCon_DESTROY  =  3;//   On_P2PeerCon_DESTROY
const P2PsigID P2PsigCon_SHUTDOWN =  4;//   On_P2PeerCon_SHUTDOWN
const P2PsigID P2PsigCon_CLOSEONIDLE=5;//
const P2PsigID P2PsigCon_RECV     =  6;//      P2PeerMsg receipt

                                       // P2Peerio signals
const P2PsigID P2PsigIO_ACK       =  7;//   P2PeerMsg acknowledgement
const P2PsigID P2PsigID_PKEY      =  8;

                                       // P2PeerCon signals (continued)
// NOTES: 7 and 8 belong to P2Peerio above.  Both families travel in the same
//        OVERLAPPEDcon::nSigID field and are told apart only by which handler
//        dequeues them, so the numbering is shared and must not be reused.
const P2PsigID P2PsigCon_WAKEUP   =  9;//   Cancels a pending P2PsigCon_CLOSEONIDLE

///////////////////////////////////////////////////////////////////////
//  P2PeerCon[nection] management
//  NOTES: Instances of these objects wholly manage single P2Peer
//         connections.  Collections of P2PeerCon objects are collated
//         and supervised by P2PeerHub's
//
//  Per-source accept accounting block, shared by a SERVICE with every
//  connection it accepts.  Opaque here on purpose: it owns a map and a lock,
//  neither of which belongs in a header this widely included, and nothing
//  outside P2PeerCon.cpp has any business reaching into it.  A shared_ptr to an
//  incomplete type is well-formed as a member - the deleter is captured where
//  the type IS complete, which is where the block is made
struct P2PeerConSourceTally;

class Targetcore_EXT P2PeerCon : public P2PeerConPlc
{
      friend
        P2Peerio;
      friend Targetcore_EXT DWORD
        PumpP2Pmsg ( DWORD, P2PsigID& );
      void
        RenderThisSafe();

    // Constructors, destructors and factories
    public:
        P2PeerCon ( );
        P2PeerCon ( P2PaddrSTR pThatP2PaddrSTR
                  , P2Peerio   *pP2Peerio = 0 );
        P2PeerCon ( P2Peerio   *pP2Peerio );
      virtual
       ~P2PeerCon ( );
      virtual P2PeerCon*
        AcceptSpawn ( P2PeerCon *pCon );
      //  The origin of the endpoint this SERVICE has just accepted and still
      //  owns, or 0 when this transport has no such notion.
      //  NOTES: Called ON THE SERVICE, during the accept, at the one moment the
      //         half-accepted endpoint is still reachable - the transport hands
      //         it to the child immediately afterwards
      //       : 0 is the correct answer for a point-to-point transport and is
      //         what the base returns.  A serial line or a DMX universe has one
      //         peer by construction; there is no share for one origin to take
      //         more than, and inventing a key so the bound "applies" would
      //         make it apply to nothing
      virtual P2PsourceKey
        AcceptSourceKey ( ) const { return 0; }

    // Accept admission control
    // NOTES: Set on the SERVICE connection, before or after it listens.  An
    //        accepted connection inherits the login deadline from the service
    //        that spawned it (AcceptSpawn), and never the cap - a cap on an
    //        accepted connection would bound connections it does not accept
    //      : The refusal itself is transport-specific, because only the
    //        transport knows how to discard a half-accepted endpoint.
    //        P2PeerConWsa closes the accepted socket; refer AcceptSpawn there
    public:
      void
        SetMaxAccepted   ( long xMax );
      long
        GetMaxAccepted   ( ) const { return m_xMaxAccepted.load ( ); }
      // Live accepted children of this service. Cheap, and exact only in the
      // sense any concurrent counter is - it is read to admit or refuse, and
      // one connection either side of the cap is not a security property
      long
        GetAcceptedCount ( ) const
        { return m_pxAccepted->load ( ); }
      //  ONE load of the bound, not two. Read twice, a SetMaxAccepted landing
      //  between them could answer "bounded" to the first and compare against
      //  a different number in the second
      bool
        AcceptAtCapacity ( ) const
        { const long xMax = m_xMaxAccepted.load ( );
          return xMax > 0 && GetAcceptedCount ( ) >= xMax; }

      // Per-source bound (Stage 4 step 11)
      // NOTES: The cap above counts a SERVICE's children and cannot tell 1024
      //        connections from one peer apart from one each from 1024 peers,
      //        so one source can take every slot and the cap reads as held
      //      : Also set on the SERVICE, also 0 for unlimited, and also NOT
      //        inherited by a child - for the same reason the cap is not
      //      : The P2P address is NOT the key and cannot be: it is not known
      //        until a login that a peer holding slots has not performed.  The
      //        key is what the transport can name at accept - refer
      //        AcceptSourceKey() below
      void
        SetMaxAcceptedPerSource ( long xMax );
      long
        GetMaxAcceptedPerSource ( ) const
        { return m_xMaxAcceptedPerSource.load ( ); }
      // Live accepted children of this service FROM one source.  0 for an
      // unknown source, and 0 when nothing has been accepted from it
      long
        GetAcceptedCountFromSource ( P2PsourceKey xSource ) const;
      // NOTES: A zero key is never at capacity.  A transport that cannot name
      //        its source must not be refused by a bound that cannot see it
      bool
        SourceAtCapacity ( P2PsourceKey xSource ) const;
      // Inbound backpressure (Stage 4 step 12)
      // NOTES: Not configured per connection and deliberately so.  The
      //        pressure being relieved is the PROCESS's message budget, which
      //        no single connection owns and none of them can see the size of;
      //        the marks are set once, for the process, by
      //        SetP2PmsgBudgetMarks
      //      : What is per-connection is the DECISION and its attribution -
      //        which peer was told to wait, and how often
      bool
        IsRecvThrottled      ( ) const { return m_bRecvThrottled; }
      DWORD
        GetRecvThrottleCount ( ) const { return m_cRecvThrottled; }
      void
        SetLoginDeadline ( P2Pmsecs_t uMSec );
      P2Pmsecs_t
        GetLoginDeadline ( ) const { return m_xLoginDeadline.load ( ); }
      // Arms m_uLoginTimerID for this connection. No-op when the deadline is
      // 0, or when a timer is already running, so calling it twice is safe
      void
        ArmLoginDeadline ( );

    // IOCP Integration
    public:
      void
        CreateIOCP ( HANDLE hFile );
      virtual bool
        On_QueuedCompletionStatus ( DWORD dwError
                                  , DWORD dwBytes
                                  , OVERLAPPEDcon *pOVERLAPPEDcon );
      virtual OVERLAPPEDcon*
        MakeOVERLAPPED ( DWORD dwBytesMax = 0 );
      virtual OVERLAPPEDcon*
        DropOVERLAPPED ( OVERLAPPEDcon *pOVERLAPPEDcon
                       , bool bNotify = true );
      // hrPost is the completion's OWN status, and it has to be PASSED
      // rather than assigned by the caller beforehand: prepareOVERLAPPED()
      // sets hr = S_OK and PostOVERLAPPED() calls it, so an hr written before
      // the post is erased by it.  Defaulted, so every caller that posts a
      // success is unchanged.  Refer P2PeerCon::PostOVERLAPPED
      void
        PostOVERLAPPED ( OVERLAPPEDcon *pOVERLAPPEDcon
                       , HRESULT        hrPost = S_OK );
      void
        prepareOVERLAPPED ( OVERLAPPEDcon *pOVERLAPPEDcon );
      void
        releaseOVERLAPPED ( OVERLAPPEDcon *pOVERLAPPEDcon );
      void
        DrainOVERLAPPED ( OVERLAPPEDcon *pOVERLAPPEDcon );
      // True while any member OVERLAPPED is still queued, i.e. while this
      // connection is still OWED a completion that holds a reference on it.
      // For the teardown drains - refer DrainPortOfOVERLAPPED()
      bool
        HasQueuedOVERLAPPED ( ) const;
      virtual void
        Signal ( P2PsigID nSigID
               , void *pvData = 0, int iDataSize = 0 );
      // True when this read is being WITHHELD because the process message
      // budget is at its high mark.  Has the side effect of applying the hold
      // on the transition, which is why it is not named like a predicate:
      // it is the decision, taken in the one place that can act on it
      bool
        HoldRecvForBackpressure ( );
      // Arms a read on a connection that has one withheld.  NOT
      // PostOVERLAPPED: that refuses a recv buffer whose pBuffer the io layer
      // freed on its first call, which is every connection that has ever
      // received anything.  Signal(P2PsigCon_RECV) routes here
      void
        RearmRecv ( );
      // The receive loop's half of the login hold: true, and the connection
      // marked parked, when a hold is in place; false otherwise
      bool
        ParkForLogin ( );
      // Ends the login hold (ConState_LoginHold) and re-arms the read it
      // withheld, if the loop had parked.  Called wherever ConState_Login is
      // set; a no-op when no hold is in place
      void
        ReleaseLoginHold ( );
      // Queues a handshake message (Login, LoginAck) AHEAD of any application
      // message already waiting, behind any handshake already queued.  Refer
      // its definition for the failure it exists for
      void
        PostHandshakeP2PeerMsg ( P2PeerMsg *pMsg );
      // The send path's dequeue: GetP2PeerMsg(), except that a CLIENT
      // connection sends only handshake messages until its login completes
      // (ConState_Login).  bHeld says application messages wait on the
      // login - not idle
      P2PeerMsg*
        GetSendableP2PeerMsg ( bool& bHeld );
      // Does a transport read that COMPLETES WITH ZERO BYTES on this
      // connection mean the peer closed?  On a socket it does - that is FIN,
      // and it is the only notification of an orderly close a stream socket
      // gives.  On the serial and pipe transports it does NOT: an overlapped
      // ReadFile against a handle carrying COMMTIMEOUTS completes with zero
      // bytes on a read timeout, with the peer still there, so answering yes
      // here would drop a live connection on a quiet line.  Default is
      // therefore NO and P2PeerConWsa overrides it; refer F-S4-1
      virtual bool
        RecvZeroIsOrderlyClose ( ) const { return false; }

    // Timers
    public:
      PITimerID
        SetPITimer   ( P2Pmsecs_t uMSecDelay, DWORD dwUserKey = 0 );
      virtual void
        On_PITimer   ( bool bCancel
                     , PITimerID nPITimerID, DWORD dwUserKey );
      virtual void
        Drop ( P2Pevent *pEVENT );

    // P2PeerMsg Management
    public:
      virtual P2PeerMsg*
        PostP2PeerMsg ( P2PeerMsg *pMsg );
      void
        FlushP2PeerMsg ( );
      P2PeerMsg*
        GetP2PeerMsg ( );
      INT_PTR
        GetP2PeerMsgCount ( );

    // Connection state operations
    // NOTES: Thread safe operations used to manage connection
    //        state.  Reference from P2PeerCon_MAP handlers only
    public:
      virtual P2Pmsecs_t
          Restart  ( P2Pmsecs_t uiMsecDelay = 0 );
      virtual void
        OnStartup  ( );
      virtual bool
          Listen   ( );
      virtual void
        OnListen   ( );
      virtual bool
          Accept   ( );
      virtual P2PeerCon*
        OnAccept   ( );
      virtual void
        OnAccept   ( CP2Paddress oThatP2Paddr );
      virtual bool
          Connect  ( );
      virtual void
        OnConnect  ( );
      virtual void
          PKeyXChange ( const void *pvPKeyXChange, P2Psize_t iSize );
      virtual void
        OnPKeyXChange ( const void *pvPKeyXChange, P2Psize_t iSize );
      virtual void
          PKeyXChangeAck ( const void *pvPKeyXChange, P2Psize_t iSize );
      virtual void
        OnPKeyXChangeAck ( const void *pvPKeyXChange, P2Psize_t iSize );
      virtual void
          Login    ( P2PaddrSTR strThatP2Paddr
                   , const void *pvLoginMsg, P2Psize_t nSize );
      virtual void
          Login_Fractal ( P2PaddrSTR strThisP2Paddr, P2PaddrSTR strThatP2Paddr
                        , const void *pvLoginMsg, P2Psize_t nSize );
      virtual void
        OnLogin    ( const P2Paddr& oP2Paddr );
      virtual BOOL
          LoginAck ( const P2Paddr& oThatP2Paddr
                   , const void *pvLoginAck, P2Psize_t nSize );
      virtual void
        OnLoginAck ( const P2Paddr& oThisP2Paddr
                   , const P2Paddr& oThatP2Paddr );
      virtual void
        OnLoginAck_Static ( const P2Paddr& oThisP2Paddr
                          , const P2Paddr& oThatP2Paddr );
      virtual void
        OnLoginAck_Fractal( const P2Paddr& oThisP2Paddr1
                          , const P2Paddr& oThatP2Paddr1 );
      virtual void
          Close    ( );
      virtual conRESULT
        OnClose    ( );
      virtual void
          Shutdown ( );
      virtual BOOL
        OnShutdown ( );

    // Internals
    protected:
      virtual void
        PerformIFaddrTransform ( BOOL bSoR, P2PeerMsg *pMsg );

    // Troubleshooting
    public:
      void
        AssertValid ( ) const;
      virtual LPCTSTR
        GetVisualRTSummary ( );
      virtual P3PmsgItem
        SetP2PeventFParams ( LPCTNAM lpszVar );
      virtual P3PmsgItem
        Serialise ( LPCTNAM lpszVar );

    // Properties
    public:
      const P2Padomain&
        GetP2Padomain ( ) const;
      const P2Paddr&
        GetP2Paddress ( );
      //  CopyP2Paddress -- ANY thread. GetP2Paddress() is a reference, good
      //  only on the connection's own pump: login rewrites the address there,
      //  and a reader elsewhere would read the string while it is rewritten.
      //  This copies it under the lock those writes take.  3.3.2
      P2Paddr
        CopyP2Paddress ( );
      BOOL
        SetP2Paddr ( P2PaddrSTR strP2Paddress );
      const P2Paddr
        GetP2PaddrHub ( ) const;
      void 
        SetIFaddrTransform ( P2PeerIDmap_e eIFaddrTrans );
      void
        SetP2Peerio ( P2Peerio *pP2Peerio );
      P2Peerio*
        GetP2Peerio ( );
      //  STATE, AND WHICH THREAD MAY CALL WHICH. The rule used to be written
      //  once, on the writer side, inside a function about something else.
      //  Stated here because that is where a caller looks.
      //    SetState  -- callable from ANY thread. The clear and the set are
      //                 ONE transition, so no reader observes the word with
      //                 dwRemove taken out and dwAdd not yet put in, and two
      //                 concurrent callers compose instead of overwriting.
      //                 Returns the value THIS call installed, which is a
      //                 defined answer where re-reading the member is not.
      //                 Convention still puts connection-state writes on the
      //                 owning thread -- refer m_dwState - and that remains
      //                 the right shape; this makes the exceptions defined
      //                 rather than undefined.
      //    GetState  -- ANY thread. A masked snapshot. Do not test it as a
      //                 bool: it is true when ANY masked bit is set, which is
      //                 what P2PeerHub's upcast gate got wrong.
      //    HasState  -- ANY thread. ALL masked bits, which is the test you
      //                 almost always want.
      //  A snapshot is a snapshot on every one of them: the state may change
      //  the instant after it is returned, and no accessor here can or should
      //  pretend otherwise.
      DWORD
        SetState( DWORD dwAdd, DWORD dwRemove );
      DWORD
        GetState( DWORD dwMask = ~0 );
      bool
        HasState ( DWORD dwMask );
      P2PeerConMode_e
        GetMode ( );
      virtual DWORD_PTR
        GetUDState ( );
      P2Pevent*
        SetP2Pevent ( P2PeventSP& spP2Pevent );
      P2Pevent*
        GetP2Pevent ( );

      LPCTSTR
        EncodeP2Pmsg_t ( P2Pmsg_t nMsg );
      virtual bool
        HasDroppedOut ( HRESULT hr );

    // Peer login authentication
    // NOTES: The POLICY lives on the hub (refer P2PeerHub.h). What lives
    //        here is per-connection RUNTIME state only - the nonce this
    //        connection signed and the length of the block that was
    //        verified off the front of its login. Neither is configuration,
    //        so neither is copied by AcceptSpawn(): an accepted connection
    //        performs its own login and derives its own values. That is why
    //        forgetting a line in AcceptSpawn cannot weaken this
    //      : GetAuthStripLen() is what the P2PSig_ConLogin dispatcher uses
    //        to hide the block from the application. Non-zero ONLY after a
    //        signature verified - never on the strength of the magic alone
    public:
      P2PeerHub*
        GetAuthHub ( );
      size_t
        GetAuthStripLen ( ) const { return m_cbAuthStrip; }

      // POSTURE. F-S6-2: until these existed, a running hub
      // could be asked its Version, its queue depth and how many peers it was
      // holding, and not one thing about whether any protection was on. F-S6-1
      // is why that is a finding rather than a wish - for two days "this hub
      // requires authentication" and "this connection is encrypted" were
      // different facts, and nothing inside the process or outside it could
      // have discovered they had come apart.
      //
      // Three separate questions, deliberately not collapsed into one:
      //
      //   IsAuthenticated() - did a SIGNATURE verify on this connection. It is
      //     m_cbAuthStrip, which is set only by AuthGateInbound on AuthOk and
      //     never on the strength of the magic alone, so it cannot report a
      //     login that was merely well-formed.
      //   GetAuthPeer()     - WHO it verified as: the source address the
      //     transcript covered, which is the identity the allow-list is keyed
      //     on. Empty until a signature verifies. It is not GetP2Paddress():
      //     that is what the peer CLAIMS and is set for an unauthenticated
      //     connection too, and a posture accessor that reported a claim as an
      //     identity would be worse than no accessor.
      //   IsKeyXDone()      - did the session key agreement complete. Separate
      //     from the first on purpose, because F-S6-1 was exactly these two
      //     coming apart, and an accessor that ANDed them would have hidden it.
      //
      // Cypher state is asked of the io object (P2Peerio::IsCypherActive), not
      // stored here, because whether the hooks run is a property of the io
      // subclass the transport constructed - which was F-S6-3.
      //
      //   IsCypherActive() - is a cypher installed AND consulted.
      //   LeavesProcess()  - do this connection's frames leave this process.
      //
      // The pair, not either one. A transport that answers true and false is
      // a plaintext wire on a keyed connection, and P2PeerCon::KeyXDerive
      // refuses to arm one; DMX answers false and false and is the tree's one
      // legitimate exemption. Reporting both is what lets a reader tell those
      // two apart without reading the transport, which is what F-S6-3 was.
      bool
        IsAuthenticated ( ) const { return m_cbAuthStrip != 0; }
      bool
        IsKeyXDone      ( ) const { return m_bKeyXDone; }
      const P2Paddr&
        GetAuthPeer     ( ) const { return m_oAuthPeer; }
      bool
        IsCypherActive  ( );
      bool
        LeavesProcess   ( );

      //  VNet mount (p2p_PeerLan_L7b.md §7).  [VNet:]addr: V:x is x inside the
      //  network MOUNTED at the hub V.  A mount is a connection from hub H in
      //  one network to hub P in another; on H's side everything beyond it is
      //  addressed H:..., on P's side everything on H's side is P:...
      //    - Routing: H's hub sends every message whose VNet is H here (R4)
      //    - Crossing (send side, before seal and attest): Dst H:x -> x and
      //      Src s -> P:s.  The login and its ack are signed over the same
      //      rewritten addresses, so their signatures match the wire (R5)
      //    - A GATEWAY, not a pipe: a body sealed into H's network is opened,
      //      the origin's relay attestation is dropped, and the next hop on
      //      the far side seals and attests under its own identity (R6)
      //    - Source binding: a mount peer may present any source whose VNet is
      //      H - it is the gateway to that whole network - and nothing else (R7)
      //  Set it before PostP2PeerCon, on BOTH ends: a client connection, or the
      //  service whose accepted children are mounts.  strPeerHub is P, the hub
      //  on the far side; null or empty makes it an ordinary connection
      //  NOTES: Unicast only.  A broadcast or upcast copy is NOT carried across:
      //         its scope names a subtree or a chain in one network, and there
      //         is no honest rewrite of it into another
      void
        SetVNetMount    ( P2PaddrSTR strPeerHub );
      bool
        IsVNetMount     ( ) const { return !m_oVNetPeer.IsNull ( ); }
      const P2Paddr&
        GetVNetPeer     ( ) const { return m_oVNetPeer; }

      //  What this TRANSPORT can vouch for, and what the hub's per-class link
      //  policy is read with.
      //  NOTES: TrustClass() is the transport's own answer and is a VIRTUAL on
      //         the class - it is never copied by AcceptSpawn, so a child of a
      //         DMX service is InProcess for the same reason it is a
      //         P2PeerConDmx, and a forgotten line in that function cannot
      //         reach it.  The base answers Wire, exactly as
      //         P2Peerio::LeavesProcess() answers true, and for the same
      //         reason: a transport that has not thought about the question
      //         must not be given the benefit of it
      //       : DemoteTrust() is the operator's override and it can only
      //         TIGHTEN.  A pipe an operator does not believe is local is a
      //         wire; a wire an operator "trusts" is still a wire, because a
      //         promise this library cannot check is not a fact it can act on.
      //         There is deliberately no PromoteTrust
      //       : EffectiveTrust() is min(TrustClass(), the demotion) and is what
      //         every policy question reads.  It is the ONE per-object piece of
      //         state here, it is copied by AcceptSpawn, and losing that copy
      //         makes a child read the class its transport vouches for rather
      //         than a weaker one - the safe direction, and pinned by the gate
      //         test rather than left to the direction
      virtual P2PeerConTrust_e
        TrustClass      ( ) const { return P2PeerConTrust_Wire; }
      void
        DemoteTrust     ( P2PeerConTrust_e eNoBetterThan );
      P2PeerConTrust_e
        EffectiveTrust  ( ) const;

      //  THE FENCE, asked from the CONNECTION side.
      //  NOTES: P2PeerHub::PostP2PeerCon enforces RequireTrustAtLeast() when a
      //         connection JOINS a hub, and at that moment a service has no
      //         handle: a pipe answers from its access mode and a socket from
      //         its listen scope, both of which are INTENTIONS that can still
      //         change, and an accepted child never passes through that
      //         function at all.  These are how the same fence is asked again
      //         at the moments the class becomes a FACT - when a listener
      //         creates its handle, and when a service is about to spawn a
      //         child - so the property the fence states holds for the links
      //         that carry traffic and not only for the objects that were
      //         posted
      //       : TrustFenceRefusesClass() takes the class a connection is ABOUT
      //         to have, so a service can ask on behalf of a child that does
      //         not exist yet.  It applies this object's ceiling itself, which
      //         is the ceiling the child will inherit, so the two readings
      //         cannot differ
      //       : Both answer FALSE for a connection with no governing hub, and
      //         for a hub with no fence.  A fence that cannot be read refuses
      //         nothing - the same direction P2PeerHub::GetRequiredTrust()
      //         takes, and for the reason written there
      P2PeerConTrust_e
        TrustFenceFloor ( );
      bool
        TrustFenceRefusesClass ( P2PeerConTrust_e eClass );
      bool
        TrustFenceRefuses      ( );

    // Attributes
    public:
      HANDLE           m_hP2PmsgCon;
      DWORD            m_hCPortP2PumpID;
      HANDLE           m_hCPort;
      P2Pmsecs_t       m_uAutoRestart;
      P2PeerTarget    *m_pP2PeerTarget;
    protected:
      CRITICAL_SECTION m_oCSectMsgQue;
      P2PeerMsgRing    m_oMsgQue;
      P2Pevent        *m_pEvent;
      HANDLE           m_hFile;
      HANDLE           m_hFileCPort;
      UINT_PTR         m_dwCompletionKey;
      P2Peerio        *m_pP2Peerio;

      P2PeerMsg       *m_pP2PeerMsgSend;
      P2Pmsecs_t       m_iRecvTimeout;

      OVERLAPPEDcon   *m_pOVERLAPPEDsend;
      OVERLAPPEDcon   *m_pOVERLAPPEDrecv;
      OVERLAPPEDcon   *m_pOVERLAPPEDaccept;
      OVERLAPPEDcon   *m_pOVERLAPPEDconnect;

      //  ATOMIC, and the reason is a measurement rather than a preference.
      //  This word is WRITTEN on the IOCP thread that owns the connection --
      //  the rule stated at P2PeerCon.cpp's P2PsigCon_WAKEUP note, which every
      //  writer in this library obeys and which P2PeerWeb's WebGateHub cites
      //  when it signals rather than dropping in place. It is READ from
      //  anywhere: HasState() and GetState() are public, the relay loops in
      //  P2PeerHub call them per connection per message, and an application
      //  that wants to know when a connection is ready has no other way to
      //  ask. Plain, that pairing is a data race by the memory model, and TSan
      //  reported it on p2p_ucastgate -- write in SetState from a hub thread
      //  against a read in HasState from main.
      std::atomic<DWORD> m_dwState;

      PITimerID        m_uRestartTimerID;
      PITimerID        m_uLoginTimerID;

      // Inbound backpressure.  m_uThrottleTimerID is the poll that decides
      // when to resume; m_bRecvThrottled says a read is being withheld RIGHT
      // NOW and is what stops a second hold stacking a second timer;
      // m_cRecvThrottled is cumulative and never falls, because the question
      // an operator asks is how often this peer has had to be held rather
      // than whether it happens to be held at the instant they looked
      PITimerID        m_uThrottleTimerID;
      bool             m_bRecvThrottled;
      DWORD            m_cRecvThrottled;

      // Accept admission control - service-side bounds on inbound connections
      // NOTES: A SERVICE accepted without limit until 2026-08-16: nothing
      //        counted its children and nothing refused the next one, so an
      //        unauthenticated peer could hold as many sockets open as the
      //        machine had descriptors.  That is the one exposure category the
      //        login/seal work never touched, because it is spent before a
      //        login is ever attempted
      //      : m_pxAccepted is SHARED between the service and every connection
      //        it spawns, deliberately, so that neither has to outlive the
      //        other.  A raw back-pointer to the service would dangle whenever
      //        a child outlived its parent at hub teardown, and the counter is
      //        the only thing either of them needs from the other
      //      : m_xMaxAccepted is read on the SERVICE only.  0 = unlimited,
      //        which is what a client or an accepted connection always is
      //      : ALLOCATED IN THE CONSTRUCTOR, not on the first AcceptSpawn(),
      //        and the laziness it replaces was a data race rather than an
      //        optimisation.  A service allocated its block on the pump thread
      //        while the owner thread was reading the same pointer through
      //        GetAcceptedCount() - TSan, p2p_conreap, 2026-09-17.  Nothing
      //        cheaper than an unconditional allocation fixes that without a
      //        lock on a path that is meant to be free, and what the laziness
      //        saved was one 32-byte control block per connection that never
      //        accepts anything.  Paid, gladly
      //      : m_xMaxAccepted is ATOMIC because SetMaxAccepted is documented to
      //        work on a LIVE service - "lowering it below the current count
      //        refuses the NEXT connection" is a statement about a service
      //        already accepting - so the owner thread writes it while the pump
      //        thread reads it in AcceptAtCapacity()
      std::shared_ptr<std::atomic<long>>
                       m_pxAccepted;
      std::atomic<long>
                       m_xMaxAccepted;
      // Per-source accounting.  Shared with every child for exactly the reason
      // m_pxAccepted is, and allocated in the constructor for exactly the
      // reason it is: a child that outlives its service still has somewhere to
      // give its slot back to, and a tally pointer written on the pump thread
      // is a tally pointer somebody else is reading
      // NOTES: m_xMaxAcceptedPerSource is read on the SERVICE only
      //      : m_xAcceptSource is the key THIS connection was counted under -
      //        non-zero exactly when it holds a per-source slot, so it is both
      //        the flag and the key and the two cannot disagree.  The service
      //        holds the tally to read it and never counts itself, which is why
      //        the tally pointer cannot be the test
      std::shared_ptr<P2PeerConSourceTally>
                       m_pxSourceTally;
      std::atomic<long>
                       m_xMaxAcceptedPerSource;
      P2PsourceKey     m_xAcceptSource;
      // Whether THIS connection is one of the counted children, as opposed to
      // the service holding the counter to read it.  Both hold the pointer, so
      // the pointer cannot be the test, and the mode cannot either - a 232
      // service morphs itself into an accepted connection, which would
      // decrement a count it never incremented
      bool             m_bAcceptCounted;
      // Login deadline. NOTES: The timer this arms has been complete since the
      //        import - On_PITimer() throws "Login timed out" on expiry, and
      //        OnLogin()/OnClose()/~P2PeerCon() all cancel it - but the one
      //        line that ARMED it sat commented out in P2PeerTarget.cpp, so a
      //        peer that connected and never logged in was never dropped.
      //        Milliseconds; 0 disables
      //      : Atomic for the same reason m_xMaxAccepted is - the owner sets it
      //        on the service, and AcceptSpawn() reads it on the pump thread to
      //        hand each accepted child the value current at its spawn
      std::atomic<P2Pmsecs_t>
                       m_xLoginDeadline;

      P2Padomain       m_oP2Padomain;
      P2Paddr          m_oThisP2Paddr_, m_oThisP2Paddr1;
      //  A subclass must not write m_oThatP2Paddr directly after login: the hub's
      //  route index would not see it (refer AssignP2PmsgConAddr)
      P2Paddr          m_oThatP2Paddr, m_oThatP2Paddr1;
      P2PeerIDmap_e    m_eP2PeerIDmap;
      P2Paddr          m_oVNetPeer;      // VNet mount: the far hub P; null = not a mount

      P2PString         *m_pstrVisualSummary;
      P2PeerConMode_e  m_eP2PeerConMode;

      // The operator's trust CEILING for this connection - refer DemoteTrust().
      // Initialised to P2PeerConTrust_InProcess, which is the top of the enum
      // and therefore "no ceiling": until somebody demotes it the transport's
      // own answer stands unmodified. It is the only per-object state behind
      // EffectiveTrust(), and it is copied by AcceptSpawn
      P2PeerConTrust_e m_eTrustCeiling;

      // Peer login authentication - per-connection runtime state
      unsigned char    m_AuthNonce[16];  // the nonce this login signed
      bool             m_bAuthNonce;     // ...and whether it is set
      size_t           m_cbAuthStrip;    // verified block bytes to hide
      P2Paddr          m_oAuthPeer;      // identity the signature verified as

      // Session key agreement - per-connection runtime state
      // NOTES: Ephemeral, per connection, and never copied by AcceptSpawn():
      //        an accepted connection runs its own agreement.  A key that
      //        outlived one connection would be a key worth stealing
      void            *m_pKeyX;          // p2pcng::EcdhP256, this end's pair
      unsigned char    m_KeyXPubThis[64];
      unsigned char    m_KeyXPubThat[64];
      unsigned char    m_KeyXBind[32];   // AuthChannelBind() over both points
      bool             m_bKeyXBound;     // ...and whether it is set
      bool             m_bKeyXDone;      // agreement complete, cypher posted
      bool             m_bKeyXClient;    // this end opened the connection

      // Login held back until the agreement completes
      // NOTES: The application calls Login() from its On_ConConnect handler
      //        and must not have to know that a key exchange runs first, so
      //        the payload it passed is parked here and sent on the ack
      unsigned char   *m_pLoginDefer;
      size_t           m_cbLoginDefer;
      bool             m_bLoginDefer;

    // Internals
    protected:
      // Returns the per-session agreement and login-authentication state to
      // what the constructor left: no ECDH pair, no binding, not keyed, no
      // parked login, no nonce, no verified peer. Called by Restart(), which
      // reuses this object for a NEW session - the cypher has already gone
      // with the socket (P2Peerio::Reset), and state that outlived it made the
      // restarted login skip the agreement (F-L7-2). Also the destructor's
      // release of the same state.
      void
        KeyXReset ( );

      // VNet mount helpers (refer SetVNetMount).  The two address rewrites are
      // shared by the send path and the login signers, so what is signed is
      // what goes on the wire.  VNetMountOut returns false to DROP the message
      // (never the link): a message the mount cannot carry honestly
      P2PString
        VNetWireSrc ( P2PaddrSTR strSrc ) const;
      P2PString
        VNetWireDst ( P2PaddrSTR strDst ) const;
      bool
        VNetMountOut ( P2PeerMsg *pMsg );

      // Verifies the auth block on an inbound Login/LoginAck when the hub
      // requires one. On refusal it deletes pMsg and throws, exactly as the
      // domain and source-binding checks do, so the connection is dropped
      // before OnLogin() can set ConState_Login.
      void
        AuthGateInbound ( P2PeerMsg *pMsg, bool bAck );

      // Gates an inbound APPLICATION message: refuses it before login, and
      // refuses a source that is not the logged-in identity (SECURITY_REVIEW
      // M2). On refusal it deletes pMsg and throws, so the connection is
      // dropped and the pump never sees the message. Shared by the socket
      // receive path and the P2PsigCon_MSG injection path, so the two cannot
      // drift - a check on one route only is a check with a way around it.
      void
        GateAppMsgInbound ( P2PeerMsg *pMsg );

      // Attaches this hub's origin attestation to an outbound APPLICATION
      // message, when the hub requires relay attestation and is entitled to
      // speak for the message's source. The counterpart of the ancestor half
      // of GateAppMsgInbound: that gate can only check a signature if
      // something made one.
      //
      // Never throws and never refuses to send. A message that cannot be
      // attested here - wrong hub for the source, no identity key, already
      // carrying an origin's block - goes out exactly as it would have. The
      // enforcement lives at the RECEIVING gate, and having only one end able
      // to refuse is deliberate: a sender that dropped its own traffic would
      // turn a receiver's policy into a sender's outage.
      void
        AttestAppMsgOutbound ( P2PeerMsg *pMsg );
      // End-to-end seal, the send half and the receive half.
      // NOTES: SealAppMsgOutbound is the ONE hook on the send path that can
      //        refuse - false means the caller must drop the message rather
      //        than send a body in clear that the operator asked to be
      //        hidden. Refer its own notes for why that is the opposite
      //        choice from AttestAppMsgOutbound's.
      bool
        SealAppMsgOutbound ( P2PeerMsg *pMsg );
      void
        OpenAppMsgInbound  ( P2PeerMsg *pMsg );
      // The end-to-end waiver's per-hop guards (Targetcore 3.6.0, the waiver's
      // default).  Refer P2PeerHub::WaiveEndToEndInProcess for all three.
      // NOTES: StaysInProcess() is NOT !LeavesProcess(): that accessor answers
      //        false for a connection with no io object, for the snapshot's
      //        sake, and here "no transport" must read as "leaves"
      //      : WaivedBodyLeavesProcess() is guard 3, asked AFTER the seal so a
      //        relay that seals is never refused by it.  TRUE means the caller
      //        drops the message
      bool
        StaysInProcess          ( ) const;
      bool
        WaivedBodyLeavesProcess ( P2PeerMsg *pMsg );
      // F-P0-15: a message whose frame exceeds the transport's send limit
      // (P2Peerio::SendP2PeerMsg returned kSendRefusedFrame).  Diagnoses it
      // and reports it to its source
      // as undeliverable; the caller deletes it and the link stays up.
      void
        RefuseOversizedOutbound ( P2PeerMsg *pMsg, DWORD dwFrame );

      // The ancestor half of GateAppMsgInbound, split out because it is the
      // only part of that gate with a policy switch and a second failure
      // vocabulary. Returns when the message may be admitted; otherwise
      // deletes pMsg and throws, exactly like its caller.
      //
      // Takes no address argument on purpose - it reads the message itself, so
      // it cannot be handed a pointer into the accessor ring that its own calls
      // have since recycled. That is not hypothetical; see the .cpp.
      void
        GateRelayInbound ( P2PeerMsg *pMsg );

      // Has this hub RELAXED the per-link protections for this link's trust
      // class? True only when the hub requires authentication AND the policy
      // it holds for EffectiveTrust() is P2PeerLinkPolicy_Open.
      //
      // NOTES: It is deliberately false for a hub with RequireAuth(false).
      //        That hub has turned the whole switch off and the reasons a
      //        login is or is not signed there are unchanged by any of this -
      //        which is what keeps an existing deployment byte-identical
      //      : It is what LoginSend/LoginAck consult before signing, and it is
      //        the second half of one decision rather than a second decision.
      //        F-S6-1 was a login SIGNED on a connection with no channel to
      //        bind it to; a relaxed link has no channel by intent, so a
      //        signature on it would recreate exactly that state - a proof
      //        naming no connection - on purpose and by default
      bool
        AuthLinkRelaxed ( );

      // Session key agreement.
      // NOTES: KeyXWanted() is the single gate - it answers "does this
      //        connection run an exchange", and everything else keys off it.
      //        An unconfigured hub answers false and none of this executes
      //      : KeyXOnRequest/KeyXOnAck consume their message; the caller
      //        deletes it and does not post it
      //      : Since the per-class link policy landed it is the composed
      //        question - the hub's switch AND this link's class - and
      //        AuthGateInbound asks THIS rather than IsAuthRequired() so the
      //        two ends of a link cannot read different halves of one switch.
      //        That separation is what F-S6-1 was
      bool
        KeyXWanted    ( );
      void
        KeyXBegin     ( );                    // client: generate, send KeyX
      void
        KeyXOnRequest ( P2PeerMsg *pMsg );    // server: reply, derive
      void
        KeyXOnAck     ( P2PeerMsg *pMsg );    // client: derive, send login
      void
        KeyXDerive    ( );                    // secret -> binding -> cypher
      void
        LoginSend     ( const void *pvLoginMsg, P2Psize_t iSize );
};

///////////////////////////////////////////////////////////////////////
//  Safe P2PeerCon container
//  NOTES: Intended for stack use from P2PeerMsg handlers.  Do not
//         allow object to persist
//       : Useful for dynamic configuration of P2PeerCon objects
//         Example: if ( ConQuery("A.B",oSafeCon) )
//                    oSafeCon -> GetP2Peerio() -> SetIFTrace ( true );
//
class Targetcore_EXT SafeP2PeerCon
{
      void
        RenderThisSafe ( );
 
    // Constructors and destruction
    public:
        SafeP2PeerCon ( );
        SafeP2PeerCon ( P2PeerCon *pCon );
       ~SafeP2PeerCon ( );

    // Operators
    public:
      SafeP2PeerCon&
        operator = ( P2PeerCon *pCon );
      P2PeerCon*
        operator -> ( ) const;

        operator P2PeerCon* ( );

        operator bool ( );

    // Attributes
    private:
        P2PeerCon  *m_pP2PeerCon;
};

//
//  Operational states
//  NOTES: Used to summarise P2PeerCon connection behaviour and
//         states
//       : BCasts AND UCasts ARE OPT-IN, AND NOTHING IN THE LIBRARY
//         SETS THEM ON AN ORDINARY CONNECTION.  The two relay bits
//         are unlike every other bit here: the rest describe what a
//         connection IS - it can send, it has logged in, it holds a
//         key - and these two describe what an application has
//         DECIDED it may carry.  A connection that has completed a
//         login is fully operational and still relays neither, so
//         On_P2PeerBCast and On_P2PeerUCast enumerate it and skip it
//       : Which is why a relay test that forgets to set one measures
//         an EMPTY LOOP and passes.  Two tests in this tree say so in
//         their own words at the line that sets the bit
//         (p2p_sealbcast.cpp On_ConLogin, p2p_ucastgate.cpp phase 1)
//         because both were written before the omission was obvious
//       : The library sets ConState_BCasts in exactly two places and
//         neither is a general connection path - the login grant in
//         P2PeerExplorer::On_XCidConLogin and the "AcceptWSA" expump
//         command handler in P2PeerHub.  It sets ConState_UCasts
//         nowhere at all
const DWORD ConState_BCasts      = (1<<0);
const DWORD ConState_UCasts      = (1<<1);
const DWORD ConState_Recv        = (1<<2);
const DWORD ConState_Send        = (1<<3);
const DWORD ConState_PKey        = (1<<4);
const DWORD ConState_Login       = (1<<5);
const DWORD ConState_CloseOnIdle = (1<<6);
//  A SERVICE setting, not a state: set on a listener (SetState(
//  ConState_AcceptUnnamed, 0)) before it accepts, and P2PeerCon::AcceptSpawn
//  gives every child an EMPTY peer address instead of a copy of the
//  listener's. For a service whose accepted peers are named afterwards by
//  OnAccept(addr), which refuses to replace an address already set - an HTTP
//  server whose browsers have no P2P identity (_OldExamples\AKAserva).
//  NOTES: The child gets its blank before it is published to the hub list, so no
//         walker on another thread can see the listener's name on it and
//         nothing has to clear it afterwards outside ThatAddrLock (3.4.3)
//       : Not carried to the child. A child accepts nothing
const DWORD ConState_AcceptUnnamed = (1<<7);
//  The login hold, two bits and one owner of the re-arm at any instant.
//    ConState_LoginHold    set by the receive loop just BEFORE it posts a
//                          Login or LoginAck to the pump: "the pump owes this
//                          connection a login"
//    ConState_LoginParked  the loop saw the hold still set and stopped
//                          reading (ParkForLogin): "and nobody is reading"
//  ReleaseLoginHold(), on the pump once ConState_Login is set, clears both and
//  re-arms the read ONLY when it was parked - if the loop had not stopped yet
//  it is still running and simply carries on.  Two bits because one cannot
//  tell those cases apart, and re-arming a read the loop is still inside puts
//  a second completion on the same OVERLAPPED (measured: 0xC0000409 on TCP
//  links, where the pump is another thread).  Drop() clears both.  State bits
//  rather than members so the exported class layout is unchanged
const DWORD ConState_LoginHold     = (1<<8);
const DWORD ConState_LoginParked   = (1<<9);

const DWORD ConBCasts_OK  = ( ConState_Send
                            | ConState_Login
                            | ConState_BCasts );
const DWORD ConUCasts_OK  = ( ConState_Send
                            | ConState_Login
                            | ConState_UCasts );
const DWORD ON_ConClose   = ( ConState_Send | ConState_Recv
                            | ConState_Login | ConState_CloseOnIdle );
const DWORD ON_ConShutdown= ( ConState_Send | ConState_Recv
                            | ConState_Login | ConState_CloseOnIdle );

                                       // P2P::nMsg alternatives
constexpr short P2P_P2Pmsg     = 0;
constexpr short P2P_Startup    = 10;
constexpr short P2P_Listen     = 1;
constexpr short P2P_Connect    = 2;
constexpr short P2P_Accept     = 3;
//constexpr short P2P_Reject     = 4;
constexpr short P2P_Close      = 5;
constexpr short P2P_Dropout    = 5;
//constexpr short P2P_Mute       = 6;
constexpr short P2P_Login      = 7;
constexpr short P2P_LoginAck   = 8;
constexpr short P2P_Notify     = 9;
constexpr short P2P_IdleNotify = 11;
constexpr short P2P_Destroy    = 12;
constexpr short P2P_PITimer    = 13;
constexpr short P2P_Shutdown   = 14;
constexpr short P2P_CypherEx   = 15;

//
//  P2Pevent::SetFParam ( const P2PmsgNode& oNode ) helpers
//  NOTES: Appends P2PmsgNode details to P2Pevent
//       : Usage
//         EVERR->MODULE
//              ->AFP(nPumpID)->AFPcon(pCon)->AFPyourObj(pYourObj)
//              ->Message("This is an event associated message")
//       : P2PmsgNode containing P2PeerCon details is appended beneath
//         the P2Pevent module node.  It should be assumed that any
//         appended parameters will have global exposure
//       : L#arg IS NOT A WIDE LITERAL, so the name arrives through
//         Msgexception.h's AFP__widen -- see the comment beside it there
#define AFPcon(arg) SetFParam(AFP__widen(#arg),arg->SetP2PeventFParams(AFP__widen(#arg)))

///////////////////////////////////////////////////////////////////////
//  Reserved connection management P2PmsgID's
//  NOTES: Such P2PmsgID's are reserved and as such issued and
//         intercepted by the underlying framework
//       : Refer P2PeerMsg.h for alternative framework list
//
static
P2PmsgID    P2Pmsg_ALL        = L"P2Pmsg*";
static
P2PmsgID    P2Pmsg_Login      = L"P2PmsgLogin";
static
P2PmsgID    P2Pmsg_LoginAck   = L"P2PmsgLoginAck";
static
P2PmsgID    P2Pmsg_CypherEx   = L"P2PmsgCypherEx";
//  Session key agreement. Intercepted and consumed inside P2PeerCon - these
//  never reach the pump, so they need no signal, no pump-map entry and no
//  application handler. The exchange is library business.
static
P2PmsgID    P2Pmsg_KeyX       = L"P2PmsgKeyX";
static
P2PmsgID    P2Pmsg_KeyXAck    = L"P2PmsgKeyXAck";


