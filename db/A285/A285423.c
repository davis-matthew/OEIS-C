/*
 * A285423  Positions of 1 in A285421; complement of A285422.
 * https://oeis.org/A285423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A285421, the limit word of the
 *            morphism 0->11, 1->011 (found by scanning the word and caching
 *            positions)
 * Range:     u8 n <= 187, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A285423_len0 = NULL;
static idx_t *A285423_len1 = NULL;
static size_t A285423_cap = 0;
static idx_t A285423_depth_cap = 0;

static void A285423_ensure_depth(idx_t n)
{
    if (!A285423_len0) {
        A285423_cap = 8;
        A285423_len0 = (idx_t *)malloc(A285423_cap * sizeof(idx_t));
        A285423_len1 = (idx_t *)malloc(A285423_cap * sizeof(idx_t));
        A285423_len0[0] = A285423_len1[0] = (idx_t)1;
        A285423_depth_cap = 0;
    }
    while (A285423_len0[A285423_depth_cap] < n || (A285423_depth_cap & 1) == 0) {
        if (A285423_depth_cap + 1 >= A285423_cap) {
            size_t new_cap = A285423_cap << 1;
            A285423_len0 = (idx_t *)realloc(A285423_len0, new_cap * sizeof(idx_t));
            A285423_len1 = (idx_t *)realloc(A285423_len1, new_cap * sizeof(idx_t));
            A285423_cap = new_cap;
        }
        idx_t d = A285423_depth_cap + 1;
        __int128 t0 = (__int128)A285423_len1[A285423_depth_cap] * 2;
        A285423_len0[d] = (t0 > (__int128)(idx_t)-1) ? (idx_t)-1 : (idx_t)t0;
        __int128 t1 = (__int128)A285423_len0[A285423_depth_cap] + (__int128)A285423_len1[A285423_depth_cap] * 2;
        A285423_len1[d] = (t1 > (__int128)(idx_t)-1) ? (idx_t)-1 : (idx_t)t1;
        A285423_depth_cap = d;
    }
}

static int A285423_get_bit(int sym, idx_t depth, idx_t pos)
{
    while (depth > 0) {
        if (sym == 0) {
            sym = 1;
            idx_t cl = A285423_len1[depth - 1];
            if (pos > cl) pos -= cl;
        } else {
            idx_t l0 = A285423_len0[depth - 1];
            if (pos <= l0) {
                sym = 0;
            } else {
                pos -= l0;
                idx_t l1 = A285423_len1[depth - 1];
                sym = 1;
                if (pos > l1) pos -= l1;
            }
        }
        depth--;
    }
    return sym;
}

static idx_t *A285423_pos = NULL;
static idx_t A285423_cnt = 0;
static idx_t A285423_pcap = 0;
static idx_t A285423_next = 1;

seq_t a(idx_t n)
{
    while (A285423_cnt < n) {
        idx_t p = A285423_next++;
        A285423_ensure_depth(p);
        if (A285423_get_bit(0, A285423_depth_cap, p) == 1) {
            if (A285423_cnt >= A285423_pcap) {
                A285423_pcap = A285423_pcap ? A285423_pcap * 2 : 1024;
                A285423_pos = (idx_t *)realloc(A285423_pos, (size_t)A285423_pcap * sizeof(idx_t));
            }
            A285423_pos[A285423_cnt++] = p;
        }
    }
    return (seq_t)A285423_pos[n - 1];
}
