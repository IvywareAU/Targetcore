//
//  RingQue.h
//
//  Description: RingQue<T>, a double-ended queue in ONE contiguous ring buffer
//               (vector storage, a head index and a count; the capacity is a
//               power of two and doubles when full).
//
//  NOTES: Used by P2PeerCon::m_oMsgQue, the connection's send queue, and by
//         P2PmsgPump::m_oP2PmsgQue, the pump's message queue (P2Pwin32.cpp).
//         Both were CList, then std::deque (Phase 5, plan step 2). The pump
//         queue only appends, pushes urgent messages at the head and takes the
//         head; the send queue also inserts mid-queue, as below.
//       : The send queue was CList<P2PeerMsg*> and then std::deque<P2PeerMsg*>.
//         That queue is kept in priority order: most posts append, but a post
//         at a more urgent priority, and every handshake post, INSERTS in the
//         middle. MSVC's std::deque holds two pointers per 16-byte block, so a
//         middle insert there walks and rotates across many small blocks, and
//         bench/mfcstd measured con_sendq_post with mixed priorities at N=64
//         about 11% slower than CList on Windows (rounds 5 and 7 separated).
//       : Here a middle insert or erase moves only the SHORTER side of the
//         ring by one slot, a run of pointer copies in one buffer, and
//         push_back / push_front / pop_front allocate nothing until the ring
//         is full. The storage is kept at its peak size, like CList's CPlex
//         blocks were.
//       : For trivially copyable T only (a pointer queue): slots are moved by
//         plain assignment and are never destroyed individually.
//       : Not thread-safe; the owner's lock serialises every use, as it did
//         for the deque.
//       : Iterators are random access and stay valid until the next insert,
//         erase, push or pop - the same rule std::deque has for middle
//         inserts, and the code using the queue already followed it.
//
#pragma once

#include <cstddef>
#include <iterator>
#include <type_traits>
#include <vector>

template <class T>
class RingQue
{
    static_assert ( std::is_trivially_copyable<T>::value, "RingQue moves slots by plain copy" );

public:
    class iterator
    {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type        = T;
        using difference_type   = std::ptrdiff_t;
        using pointer           = T*;
        using reference         = T&;

        iterator ( ) = default;
        iterator ( RingQue *pQue, size_t i ) : m_pQue ( pQue ), m_i ( i ) { }

        reference  operator*  ( ) const { return m_pQue->at ( m_i ); }
        pointer    operator-> ( ) const { return &m_pQue->at ( m_i ); }
        reference  operator[] ( difference_type n ) const { return m_pQue->at ( m_i + n ); }
        iterator&  operator++ ( ) { ++m_i; return *this; }
        iterator&  operator-- ( ) { --m_i; return *this; }
        iterator   operator++ ( int ) { iterator t = *this; ++m_i; return t; }
        iterator   operator-- ( int ) { iterator t = *this; --m_i; return t; }
        iterator&  operator+= ( difference_type n ) { m_i += n; return *this; }
        iterator&  operator-= ( difference_type n ) { m_i -= n; return *this; }
        iterator   operator+  ( difference_type n ) const { return iterator ( m_pQue, m_i + n ); }
        iterator   operator-  ( difference_type n ) const { return iterator ( m_pQue, m_i - n ); }
        friend iterator operator+ ( difference_type n, const iterator& it ) { return it + n; }
        difference_type operator- ( const iterator& o ) const { return (difference_type)m_i - (difference_type)o.m_i; }
        bool operator== ( const iterator& o ) const { return m_i == o.m_i; }
        bool operator!= ( const iterator& o ) const { return m_i != o.m_i; }
        bool operator<  ( const iterator& o ) const { return m_i <  o.m_i; }
        bool operator>  ( const iterator& o ) const { return m_i >  o.m_i; }
        bool operator<= ( const iterator& o ) const { return m_i <= o.m_i; }
        bool operator>= ( const iterator& o ) const { return m_i >= o.m_i; }

    private:
        friend class RingQue;
        RingQue *m_pQue = nullptr;
        size_t   m_i    = 0;            // logical position: 0 is the head
    };

    bool     empty ( ) const noexcept { return m_nCount == 0; }
    size_t   size  ( ) const noexcept { return m_nCount; }
    iterator begin ( ) { return iterator ( this, 0 ); }
    iterator end   ( ) { return iterator ( this, m_nCount ); }
    T&       front ( ) { return at ( 0 ); }
    T&       back  ( ) { return at ( m_nCount - 1 ); }

    void push_back ( T v )
    {
        if ( m_nCount == m_vSlot.size ( ) ) Grow ( );
        at ( m_nCount ) = v;
        ++m_nCount;
    }
    void push_front ( T v )
    {
        if ( m_nCount == m_vSlot.size ( ) ) Grow ( );
        m_nHead = ( m_nHead - 1 ) & Mask ( );
        ++m_nCount;
        at ( 0 ) = v;
    }
    void pop_front ( )
    {
        m_nHead = ( m_nHead + 1 ) & Mask ( );
        --m_nCount;
    }
    void pop_back ( ) { --m_nCount; }
    void clear ( ) noexcept { m_nHead = 0; m_nCount = 0; }

    //  Inserts v before pos; returns an iterator to it
    iterator insert ( iterator pos, T v )
    {
        size_t i = pos.m_i;
        if ( m_nCount == m_vSlot.size ( ) ) Grow ( );
        if ( i < m_nCount / 2 )
        {
            //  Head side is shorter: move [0, i) one slot towards the front
            m_nHead = ( m_nHead - 1 ) & Mask ( );
            for ( size_t k = 0; k < i; ++k ) at ( k ) = at ( k + 1 );
        }
        else
        {
            //  Tail side is shorter: move [i, count) one slot towards the back
            for ( size_t k = m_nCount; k > i; --k ) at ( k ) = at ( k - 1 );
        }
        ++m_nCount;
        at ( i ) = v;
        return iterator ( this, i );
    }

    //  Erases the element at pos; returns an iterator to the one after it
    iterator erase ( iterator pos )
    {
        size_t i = pos.m_i;
        if ( i < m_nCount / 2 )
        {
            //  Move [0, i) one slot towards the back, then drop the head
            for ( size_t k = i; k > 0; --k ) at ( k ) = at ( k - 1 );
            m_nHead = ( m_nHead + 1 ) & Mask ( );
        }
        else
        {
            //  Move (i, count) one slot towards the front
            for ( size_t k = i; k + 1 < m_nCount; ++k ) at ( k ) = at ( k + 1 );
        }
        --m_nCount;
        return iterator ( this, i );
    }

private:
    size_t Mask ( ) const noexcept { return m_vSlot.size ( ) - 1; }
    T&     at   ( size_t i ) { return m_vSlot[( m_nHead + i ) & Mask ( )]; }

    void Grow ( )
    {
        std::vector<T> vNew ( m_vSlot.empty ( ) ? 16 : m_vSlot.size ( ) * 2 );
        for ( size_t k = 0; k < m_nCount; ++k ) vNew[k] = at ( k );
        m_vSlot.swap ( vNew );
        m_nHead = 0;
    }

    std::vector<T> m_vSlot;                 // capacity: 0 or a power of two
    size_t         m_nHead  = 0;
    size_t         m_nCount = 0;
};
