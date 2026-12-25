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
//  P2PCngCrypto_ec_openssl.cpp - the P-256 classes (EcdhP256, EcdsaP256) on
//  OpenSSL 3, for BOTH platforms (plan T1c, p2p_performance.md).
//
//  Linux has always run this code: it is the EC half of P2PCngCrypto_openssl.cpp,
//  moved here unchanged so Windows can compile it too. On Windows the CNG
//  versions in P2PCngCrypto.cpp were 2-5x slower than OpenSSL's P-256 on the
//  same CPU (sign 94 vs 20 us, verify 117 vs 56 us, `openssl speed` against
//  crypto_bench, 2026-11-29), and signatures plus key agreement are most of a
//  sealed message's cost. The rest of the Windows backend - AES-GCM, SHA-256,
//  HMAC, HKDF, the CSPRNG - stays on CNG, which is as fast or faster for them.
//
//  Selection, one TU per platform for these two classes:
//
//     Linux                          -> this file (always)
//     Windows, P2PCNG_EC_OPENSSL     -> this file; P2PCngCrypto.cpp compiles
//                                       its own EcdhP256 / EcdsaP256 out
//     Windows, not defined           -> CNG, as before (TARGETCORE_EC_BACKEND=cng)
//
//  WIRE: unchanged by construction. These are the bytes a Linux peer has
//  always produced, and the CNG<->OpenSSL contract they keep (raw X||Y
//  points, raw r||s signatures, the X||Y||d private blob, the little-endian
//  raw ECDH secret) is what seal_interop and the cross-platform vectors prove.
//
#if !defined(_WIN32) || defined(P2PCNG_EC_OPENSSL)

#include "P2PCngCrypto.h"

#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/ecdsa.h>
#include <openssl/core_names.h>
#include <openssl/param_build.h>
#include <openssl/params.h>
#include <openssl/bn.h>
#include <openssl/crypto.h>

#include <vector>
#include <cstring>

#if defined(_WIN32)
//  What a STATIC libcrypto needs from Windows itself (its RNG seeding, its
//  certificate-store and socket code). Named here so every consumer - the DLL,
//  the vcxproj's DebugLib/ReleaseLib archives and whatever links them, the test
//  exes that compile this TU directly - resolves them without a build change.
#  pragma comment(lib, "ws2_32.lib")
#  pragma comment(lib, "crypt32.lib")
#  pragma comment(lib, "advapi32.lib")
#  pragma comment(lib, "user32.lib")

//  Per-thread cleanup. OpenSSL keeps state per thread (its DRBG, error queue).
//  Its own DLL frees that from DllMain on DLL_THREAD_DETACH; a STATIC libcrypto
//  has no DllMain, and OpenSSL documents that the application must then call
//  OPENSSL_thread_stop() itself. Measured without this, 2026-11-29: 7.6 KB of
//  private memory lost per exited thread that had signed (3,000 threads, 4.2 ->
//  26.4 MB). A TLS callback rather than a line in Targetcore's DllMain, because
//  it runs in whatever module this object lands in - Targetcore.dll, a consumer
//  of the DebugLib/ReleaseLib archives, a test exe - on every thread exit, and
//  is a no-op for a thread that never touched OpenSSL. The /INCLUDE lines keep
//  the linker from discarding the callback, which nothing references by name.
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>

static void NTAPI P2pcngOpenSslThreadExit ( PVOID, DWORD dwReason, PVOID )
{
    if ( dwReason == DLL_THREAD_DETACH ) OPENSSL_thread_stop();
}

//  /INCLUDE takes the DECORATED name, and x86 puts one more underscore in front
//  of every C symbol than x64 does.
#  if defined(_M_IX86)
#    pragma comment(linker, "/INCLUDE:__tls_used")
#    pragma comment(linker, "/INCLUDE:_p2pcng_openssl_tls_callback")
#  else
#    pragma comment(linker, "/INCLUDE:_tls_used")
#    pragma comment(linker, "/INCLUDE:p2pcng_openssl_tls_callback")
#  endif
#  pragma section(".CRT$XLP", long, read)
extern "C" __declspec(allocate(".CRT$XLP"))
    const PIMAGE_TLS_CALLBACK p2pcng_openssl_tls_callback = P2pcngOpenSslThreadExit;
#endif

namespace p2pcng
{
    // -------------------------------------------------------------------
    //  ECDH P-256. m_hKey holds our EVP_PKEY*; m_hAlg is unused.
    // -------------------------------------------------------------------
    EcdhP256::EcdhP256 ( ) : m_hAlg(nullptr), m_hKey(nullptr), m_bPrivate(false) { }

    EcdhP256::~EcdhP256 ( )
    {
        if ( m_hKey ) EVP_PKEY_free ( (EVP_PKEY *)m_hKey );
    }

    bool EcdhP256::Generate ( )
    {
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }
        EVP_PKEY *pkey = EVP_EC_gen ( "P-256" );   // OpenSSL 3.0+
        if ( !pkey ) return false;
        m_hKey     = pkey;
        m_bPrivate = true;
        return true;
    }

    bool EcdhP256::ExportPublic ( unsigned char pOut[] )
    {
        if ( !m_hKey || !pOut ) return false;
        //  Uncompressed point: 0x04 || X(32) || Y(32) = 65 bytes for P-256.
        unsigned char pub[65];
        size_t len = 0;
        if ( EVP_PKEY_get_octet_string_param ( (EVP_PKEY *)m_hKey,
                 OSSL_PKEY_PARAM_PUB_KEY, pub, sizeof(pub), &len ) != 1 )
            return false;
        if ( len != sizeof(pub) || pub[0] != 0x04 ) return false;
        memcpy ( pOut, pub + 1, kEcdhPubLen );     // strip the 0x04 -> raw X||Y
        return true;
    }

    //  Static agreement key persistence. Byte-for-byte the same blob layout as
    //  EcdsaP256's (X||Y||d), because both are P-256 and the on-disk container
    //  is shared - a key written by the CNG backend must load here and agree to
    //  the same secret, or a Windows peer and a Linux peer cannot talk.
    bool EcdhP256::ExportPrivate ( unsigned char pOut[] )
    {
        if ( !m_hKey || !pOut || !m_bPrivate ) return false;

        //  bn2binpad, not bn2bin: a scalar with leading zero bytes would emit
        //  a short buffer and silently shift the blob layout.
        if ( !ExportPublic ( pOut ) ) return false;

        BIGNUM *priv = nullptr;
        if ( EVP_PKEY_get_bn_param ( (EVP_PKEY *)m_hKey,
                                     OSSL_PKEY_PARAM_PRIV_KEY, &priv ) != 1 )
            return false;                          // public-only key: no scalar
        bool bOk = BN_bn2binpad ( priv, pOut + kEcdhPubLen, 32 ) == 32;
        BN_clear_free ( priv );
        return bOk;
    }

    bool EcdhP256::ImportPrivate ( const unsigned char pIn[] )
    {
        if ( !pIn ) return false;
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }
        m_bPrivate = false;

        unsigned char pt[65];
        pt[0] = 0x04;
        memcpy ( pt + 1, pIn, kEcdhPubLen );

        BIGNUM         *priv   = BN_bin2bn ( pIn + kEcdhPubLen, 32, nullptr );
        OSSL_PARAM_BLD *bld    = OSSL_PARAM_BLD_new();
        OSSL_PARAM     *params = nullptr;
        EVP_PKEY_CTX   *fctx   = nullptr;
        EVP_PKEY       *pkey   = nullptr;
        bool bOk = false;

        do {
            if ( !priv || !bld ) break;
            if ( OSSL_PARAM_BLD_push_utf8_string ( bld, OSSL_PKEY_PARAM_GROUP_NAME,
                                                   "P-256", 0 ) != 1 ) break;
            //  Both halves supplied rather than derived, so a corrupted key
            //  file is caught here instead of producing a key that agrees to
            //  a secret nobody else computes.
            if ( OSSL_PARAM_BLD_push_octet_string ( bld, OSSL_PKEY_PARAM_PUB_KEY,
                                                    pt, sizeof(pt) ) != 1 ) break;
            if ( OSSL_PARAM_BLD_push_BN ( bld, OSSL_PKEY_PARAM_PRIV_KEY, priv ) != 1 ) break;
            params = OSSL_PARAM_BLD_to_param ( bld );
            if ( !params ) break;

            fctx = EVP_PKEY_CTX_new_from_name ( nullptr, "EC", nullptr );
            if ( !fctx || EVP_PKEY_fromdata_init ( fctx ) != 1 ) break;
            if ( EVP_PKEY_fromdata ( fctx, &pkey, EVP_PKEY_KEYPAIR, params ) != 1 ) break;

            {
                EVP_PKEY_CTX *cctx = EVP_PKEY_CTX_new_from_pkey ( nullptr, pkey, nullptr );
                int chk = cctx ? EVP_PKEY_pairwise_check ( cctx ) : 0;
                if ( cctx ) EVP_PKEY_CTX_free ( cctx );
                if ( chk != 1 ) break;
            }

            m_hKey     = pkey;
            pkey       = nullptr;                  // ownership transferred
            m_bPrivate = true;
            bOk        = true;
        } while ( 0 );

        if ( pkey )   EVP_PKEY_free ( pkey );
        if ( fctx )   EVP_PKEY_CTX_free ( fctx );
        if ( params ) OSSL_PARAM_free ( params );
        if ( bld )    OSSL_PARAM_BLD_free ( bld );
        if ( priv )   BN_clear_free ( priv );
        return bOk;
    }

    bool EcdhP256::ImportPublic ( const unsigned char pIn[] )
    {
        if ( !pIn ) return false;
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }
        m_bPrivate = false;      // a directory entry, not a key we can agree with

        unsigned char pt[65];
        pt[0] = 0x04;
        memcpy ( pt + 1, pIn, kEcdhPubLen );

        EVP_PKEY_CTX *fctx = nullptr;
        EVP_PKEY     *pkey = nullptr;
        bool bOk = false;

        OSSL_PARAM params[3];
        params[0] = OSSL_PARAM_construct_utf8_string (
                        (char *)OSSL_PKEY_PARAM_GROUP_NAME, (char *)"P-256", 0 );
        params[1] = OSSL_PARAM_construct_octet_string (
                        (char *)OSSL_PKEY_PARAM_PUB_KEY, pt, sizeof(pt) );
        params[2] = OSSL_PARAM_construct_end();

        do {
            fctx = EVP_PKEY_CTX_new_from_name ( nullptr, "EC", nullptr );
            if ( !fctx || EVP_PKEY_fromdata_init ( fctx ) != 1 ) break;
            if ( EVP_PKEY_fromdata ( fctx, &pkey, EVP_PKEY_PUBLIC_KEY, params ) != 1 ) break;
            m_hKey = pkey;
            pkey   = nullptr;
            bOk    = true;
        } while ( 0 );

        if ( pkey ) EVP_PKEY_free ( pkey );
        if ( fctx ) EVP_PKEY_CTX_free ( fctx );
        return bOk;
    }

    bool EcdhP256::DeriveRawSecret ( const unsigned char pPeerPub[],
                                     unsigned char pSecretOut[] )
    {
        //  Refused for a public-only key on both backends, so the two agree on
        //  the behaviour rather than one crashing and the other erroring.
        if ( !m_hKey || !m_bPrivate || !pPeerPub || !pSecretOut ) return false;

        //  Rebuild the peer's uncompressed point (0x04 || X || Y) and import it.
        unsigned char peerPt[65];
        peerPt[0] = 0x04;
        memcpy ( peerPt + 1, pPeerPub, kEcdhPubLen );

        EVP_PKEY_CTX *fctx = nullptr;
        EVP_PKEY     *peer = nullptr;
        EVP_PKEY_CTX *dctx = nullptr;
        bool bOk = false;

        OSSL_PARAM params[3];
        params[0] = OSSL_PARAM_construct_utf8_string (
                        (char *)OSSL_PKEY_PARAM_GROUP_NAME, (char *)"P-256", 0 );
        params[1] = OSSL_PARAM_construct_octet_string (
                        (char *)OSSL_PKEY_PARAM_PUB_KEY, peerPt, sizeof(peerPt) );
        params[2] = OSSL_PARAM_construct_end();

        do {
            fctx = EVP_PKEY_CTX_new_from_name ( nullptr, "EC", nullptr );
            if ( !fctx ) break;
            if ( EVP_PKEY_fromdata_init ( fctx ) != 1 ) break;
            if ( EVP_PKEY_fromdata ( fctx, &peer, EVP_PKEY_PUBLIC_KEY, params ) != 1 ) break;

            dctx = EVP_PKEY_CTX_new ( (EVP_PKEY *)m_hKey, nullptr );
            if ( !dctx ) break;
            if ( EVP_PKEY_derive_init ( dctx ) != 1 ) break;
            if ( EVP_PKEY_derive_set_peer ( dctx, peer ) != 1 ) break;

            size_t slen = kEcdhSecLen;
            unsigned char be[kEcdhSecLen];
            if ( EVP_PKEY_derive ( dctx, be, &slen ) != 1 || slen != kEcdhSecLen ) break;

            //  OpenSSL returns the X coordinate big-endian; CNG's raw-secret KDF is
            //  little-endian. Reverse so a CNG peer and an OpenSSL peer feed HKDF the
            //  identical IKM (Risk #5).
            for ( size_t i = 0; i < kEcdhSecLen; ++i )
                pSecretOut[i] = be[kEcdhSecLen - 1 - i];
            OPENSSL_cleanse ( be, sizeof(be) );
            bOk = true;
        } while ( 0 );

        if ( dctx ) EVP_PKEY_CTX_free ( dctx );
        if ( peer ) EVP_PKEY_free ( peer );
        if ( fctx ) EVP_PKEY_CTX_free ( fctx );
        return bOk;
    }

    bool EcdhP256::DeriveRawSecret ( const EcdhP256 &oPeer,
                                     unsigned char pSecretOut[] )
    {
        //  As above minus the import: oPeer's EVP_PKEY is the one ImportPublic
        //  built and kept. EVP_PKEY_derive_set_peer still runs its default peer
        //  check, so nothing is validated less than on the raw-point path.
        if ( !m_hKey || !m_bPrivate || !oPeer.m_hKey || !pSecretOut ) return false;

        EVP_PKEY_CTX *dctx = nullptr;
        bool bOk = false;
        do {
            dctx = EVP_PKEY_CTX_new ( (EVP_PKEY *)m_hKey, nullptr );
            if ( !dctx ) break;
            if ( EVP_PKEY_derive_init ( dctx ) != 1 ) break;
            if ( EVP_PKEY_derive_set_peer ( dctx, (EVP_PKEY *)oPeer.m_hKey ) != 1 ) break;

            size_t slen = kEcdhSecLen;
            unsigned char be[kEcdhSecLen];
            if ( EVP_PKEY_derive ( dctx, be, &slen ) != 1 || slen != kEcdhSecLen ) break;

            //  Big-endian to CNG's little-endian, as above (Risk #5).
            for ( size_t i = 0; i < kEcdhSecLen; ++i )
                pSecretOut[i] = be[kEcdhSecLen - 1 - i];
            OPENSSL_cleanse ( be, sizeof(be) );
            bOk = true;
        } while ( 0 );

        if ( dctx ) EVP_PKEY_CTX_free ( dctx );
        return bOk;
    }

    // -------------------------------------------------------------------
    //  ECDSA P-256 identity. m_hKey holds our EVP_PKEY*; m_hAlg is unused.
    //
    //  WIRE CONTRACT with the CNG backend — the whole reason this class is
    //  hand-rolled rather than left to OpenSSL's defaults:
    //
    //    * Public point: raw uncompressed X||Y (64 bytes, big-endian), the
    //      0x04 prefix stripped — identical to EcdhP256 above and to what
    //      CNG's BCRYPT_ECCPUBLIC_BLOB carries after its header.
    //    * Signature: raw r||s (32+32, big-endian). CNG emits exactly this.
    //      OpenSSL emits and consumes DER SEQUENCE{INTEGER r, INTEGER s}, so
    //      this backend converts in BOTH directions. DER must never reach the
    //      wire, or a CNG peer will reject every signature we produce.
    //    * Private blob: X||Y||d (96 bytes), the CNG import format. OpenSSL
    //      does not need the public half, but the on-disk identity file is
    //      shared between platforms, so we carry and CHECK it.
    // -------------------------------------------------------------------
    EcdsaP256::EcdsaP256 ( ) : m_hAlg(nullptr), m_hKey(nullptr) { }

    EcdsaP256::~EcdsaP256 ( )
    {
        if ( m_hKey ) EVP_PKEY_free ( (EVP_PKEY *)m_hKey );
    }

    // m_hAlg is unused on this backend (OpenSSL has no algorithm handle to
    // cache); the method exists so the class layout matches the CNG twin.
    bool EcdsaP256::EnsureAlg ( ) { return true; }

    bool EcdsaP256::Generate ( )
    {
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }
        EVP_PKEY *pkey = EVP_EC_gen ( "P-256" );   // OpenSSL 3.0+
        if ( !pkey ) return false;
        m_hKey = pkey;
        return true;
    }

    bool EcdsaP256::ExportPublic ( unsigned char pOut[] )
    {
        if ( !m_hKey || !pOut ) return false;
        unsigned char pub[65];                     // 0x04 || X(32) || Y(32)
        size_t len = 0;
        if ( EVP_PKEY_get_octet_string_param ( (EVP_PKEY *)m_hKey,
                 OSSL_PKEY_PARAM_PUB_KEY, pub, sizeof(pub), &len ) != 1 )
            return false;
        if ( len != sizeof(pub) || pub[0] != 0x04 ) return false;
        memcpy ( pOut, pub + 1, kEcdsaPubLen );    // strip 0x04 -> raw X||Y
        return true;
    }

    bool EcdsaP256::ExportPrivate ( unsigned char pOut[] )
    {
        if ( !m_hKey || !pOut ) return false;

        //  X||Y first, then the scalar padded to a fixed 32 bytes (BN_bn2bin
        //  would emit a SHORT buffer for a scalar with leading zero bytes,
        //  silently shifting the blob layout — bn2binpad is mandatory here).
        if ( !ExportPublic ( pOut ) ) return false;

        BIGNUM *priv = nullptr;
        if ( EVP_PKEY_get_bn_param ( (EVP_PKEY *)m_hKey,
                                     OSSL_PKEY_PARAM_PRIV_KEY, &priv ) != 1 )
            return false;                          // verify-only key: no scalar
        bool bOk = BN_bn2binpad ( priv, pOut + kEcdsaPubLen, 32 ) == 32;
        BN_clear_free ( priv );
        return bOk;
    }

    bool EcdsaP256::ImportPrivate ( const unsigned char pIn[] )
    {
        if ( !pIn ) return false;
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }

        unsigned char pt[65];
        pt[0] = 0x04;
        memcpy ( pt + 1, pIn, kEcdsaPubLen );

        BIGNUM         *priv   = BN_bin2bn ( pIn + kEcdsaPubLen, 32, nullptr );
        OSSL_PARAM_BLD *bld    = OSSL_PARAM_BLD_new();
        OSSL_PARAM     *params = nullptr;
        EVP_PKEY_CTX   *fctx   = nullptr;
        EVP_PKEY       *pkey   = nullptr;
        bool bOk = false;

        do {
            if ( !priv || !bld ) break;
            if ( OSSL_PARAM_BLD_push_utf8_string ( bld, OSSL_PKEY_PARAM_GROUP_NAME,
                                                   "P-256", 0 ) != 1 ) break;
            //  Both halves are supplied rather than letting OpenSSL derive the
            //  point, so a corrupted identity file is caught here instead of
            //  producing a key that signs as somebody else.
            if ( OSSL_PARAM_BLD_push_octet_string ( bld, OSSL_PKEY_PARAM_PUB_KEY,
                                                    pt, sizeof(pt) ) != 1 ) break;
            if ( OSSL_PARAM_BLD_push_BN ( bld, OSSL_PKEY_PARAM_PRIV_KEY, priv ) != 1 ) break;
            params = OSSL_PARAM_BLD_to_param ( bld );
            if ( !params ) break;

            fctx = EVP_PKEY_CTX_new_from_name ( nullptr, "EC", nullptr );
            if ( !fctx || EVP_PKEY_fromdata_init ( fctx ) != 1 ) break;
            if ( EVP_PKEY_fromdata ( fctx, &pkey, EVP_PKEY_KEYPAIR, params ) != 1 ) break;

            //  Explicit consistency check: d and X||Y must belong together.
            //  EVP_PKEY_fromdata does not necessarily validate the pair.
            {
                EVP_PKEY_CTX *cctx = EVP_PKEY_CTX_new_from_pkey ( nullptr, pkey, nullptr );
                int chk = cctx ? EVP_PKEY_pairwise_check ( cctx ) : 0;
                if ( cctx ) EVP_PKEY_CTX_free ( cctx );
                if ( chk != 1 ) break;
            }

            m_hKey = pkey;
            pkey   = nullptr;                      // ownership transferred
            bOk    = true;
        } while ( 0 );

        if ( pkey )   EVP_PKEY_free ( pkey );
        if ( fctx )   EVP_PKEY_CTX_free ( fctx );
        if ( params ) OSSL_PARAM_free ( params );
        if ( bld )    OSSL_PARAM_BLD_free ( bld );
        if ( priv )   BN_clear_free ( priv );
        return bOk;
    }

    bool EcdsaP256::ImportPublic ( const unsigned char pIn[] )
    {
        if ( !pIn ) return false;
        if ( m_hKey ) { EVP_PKEY_free ( (EVP_PKEY *)m_hKey ); m_hKey = nullptr; }

        unsigned char pt[65];
        pt[0] = 0x04;
        memcpy ( pt + 1, pIn, kEcdsaPubLen );

        EVP_PKEY_CTX *fctx = nullptr;
        EVP_PKEY     *pkey = nullptr;
        bool bOk = false;

        OSSL_PARAM params[3];
        params[0] = OSSL_PARAM_construct_utf8_string (
                        (char *)OSSL_PKEY_PARAM_GROUP_NAME, (char *)"P-256", 0 );
        params[1] = OSSL_PARAM_construct_octet_string (
                        (char *)OSSL_PKEY_PARAM_PUB_KEY, pt, sizeof(pt) );
        params[2] = OSSL_PARAM_construct_end();

        do {
            fctx = EVP_PKEY_CTX_new_from_name ( nullptr, "EC", nullptr );
            if ( !fctx || EVP_PKEY_fromdata_init ( fctx ) != 1 ) break;
            if ( EVP_PKEY_fromdata ( fctx, &pkey, EVP_PKEY_PUBLIC_KEY, params ) != 1 ) break;
            m_hKey = pkey;
            pkey   = nullptr;
            bOk    = true;
        } while ( 0 );

        if ( pkey ) EVP_PKEY_free ( pkey );
        if ( fctx ) EVP_PKEY_CTX_free ( fctx );
        return bOk;
    }

    bool EcdsaP256::Sign ( const unsigned char *pData, size_t cbData,
                           unsigned char pSigOut[] )
    {
        if ( !m_hKey || !pSigOut ) return false;

        EVP_MD_CTX  *mdctx = EVP_MD_CTX_new();
        ECDSA_SIG   *es    = nullptr;
        std::vector<unsigned char> der;
        bool bOk = false;

        do {
            if ( !mdctx ) break;
            if ( EVP_DigestSignInit ( mdctx, nullptr, EVP_sha256(), nullptr,
                                      (EVP_PKEY *)m_hKey ) != 1 ) break;
            size_t cbDer = 0;
            if ( EVP_DigestSign ( mdctx, nullptr, &cbDer, pData, cbData ) != 1 ) break;
            der.resize ( cbDer );
            if ( EVP_DigestSign ( mdctx, der.data(), &cbDer, pData, cbData ) != 1 ) break;
            der.resize ( cbDer );

            //  DER -> raw r||s. Both are re-emitted at a fixed 32 bytes, since
            //  DER INTEGERs are minimal-length and may be shorter (leading zero
            //  bytes dropped) or longer (a 0x00 sign byte prepended).
            const unsigned char *p = der.data();
            es = d2i_ECDSA_SIG ( nullptr, &p, (long)der.size() );
            if ( !es ) break;
            const BIGNUM *r = nullptr, *s = nullptr;
            ECDSA_SIG_get0 ( es, &r, &s );
            if ( !r || !s ) break;
            if ( BN_bn2binpad ( r, pSigOut,      32 ) != 32 ) break;
            if ( BN_bn2binpad ( s, pSigOut + 32, 32 ) != 32 ) break;
            bOk = true;
        } while ( 0 );

        if ( es )    ECDSA_SIG_free ( es );
        if ( mdctx ) EVP_MD_CTX_free ( mdctx );
        return bOk;
    }

    bool EcdsaP256::Verify ( const unsigned char *pData, size_t cbData,
                             const unsigned char pSig[] )
    {
        if ( !m_hKey || !pSig ) return false;

        //  raw r||s -> DER for OpenSSL's verifier.
        BIGNUM      *r     = BN_bin2bn ( pSig,      32, nullptr );
        BIGNUM      *s     = BN_bin2bn ( pSig + 32, 32, nullptr );
        ECDSA_SIG   *es    = ECDSA_SIG_new();
        EVP_MD_CTX  *mdctx = nullptr;
        unsigned char *der = nullptr;
        bool bOk = false;

        do {
            if ( !r || !s || !es ) break;
            //  Takes ownership of r and s on success — do not free them below.
            if ( ECDSA_SIG_set0 ( es, r, s ) != 1 ) break;
            r = s = nullptr;

            int cbDer = i2d_ECDSA_SIG ( es, &der );
            if ( cbDer <= 0 || !der ) break;

            mdctx = EVP_MD_CTX_new();
            if ( !mdctx ) break;
            if ( EVP_DigestVerifyInit ( mdctx, nullptr, EVP_sha256(), nullptr,
                                        (EVP_PKEY *)m_hKey ) != 1 ) break;
            bOk = EVP_DigestVerify ( mdctx, der, (size_t)cbDer, pData, cbData ) == 1;
        } while ( 0 );

        if ( der )   OPENSSL_free ( der );
        if ( mdctx ) EVP_MD_CTX_free ( mdctx );
        if ( es )    ECDSA_SIG_free ( es );        // frees r/s once set0 succeeded
        if ( r )     BN_free ( r );                // only reached if set0 failed
        if ( s )     BN_free ( s );
        return bOk;
    }
} // namespace p2pcng

#endif // !_WIN32 || P2PCNG_EC_OPENSSL
