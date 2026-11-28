/*
 * A081965  Diagonal of A081964.
 * https://oeis.org/A081965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = last (n-th) term of row n of the triangle A081964, where
 *            row r holds the r smallest unused numbers coprime to r (row 1 =
 *            {1}); computed by direct simulation of the rows
 * Range:     u8 n <= 21, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned long long *A081965_last = NULL;
static size_t A081965_rows = 0;
static size_t A081965_cap = 0;
static unsigned char *A081965_used = NULL;
static size_t A081965_ucap = 0;
static unsigned long long A081965_first_free = 1;

static unsigned long long A081965_gcd(unsigned long long x, unsigned long long y)
{
    while (y) { unsigned long long t = x % y; x = y; y = t; }
    return x;
}

static void A081965_ensure_used(size_t n)
{
    if (A081965_ucap <= n) {
        size_t nc = A081965_ucap ? A081965_ucap : 256;
        while (nc <= n) nc <<= 1;
        unsigned char *t = (unsigned char *)realloc(A081965_used, nc);
        if (!t) abort();
        for (size_t i = A081965_ucap; i < nc; ++i) t[i] = 0;
        A081965_used = t;
        A081965_ucap = nc;
    }
}

static void A081965_ensure_last(size_t n)
{
    if (A081965_cap <= n) {
        size_t nc = A081965_cap ? A081965_cap : 64;
        while (nc <= n) nc <<= 1;
        unsigned long long *t = (unsigned long long *)realloc(A081965_last, nc * sizeof(unsigned long long));
        if (!t) abort();
        A081965_last = t;
        A081965_cap = nc;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t need = (size_t)n;
    A081965_ensure_last(need + 1);
    while (A081965_rows < need) {
        unsigned long long r = (unsigned long long)A081965_rows + 1;
        unsigned long long placed = 0, lastv = 0;
        unsigned long long cand = A081965_first_free;
        while (placed < r) {
            A081965_ensure_used((size_t)cand);
            if (!A081965_used[cand] && A081965_gcd(cand, r) == 1) {
                A081965_used[cand] = 1;
                lastv = cand;
                ++placed;
            }
            ++cand;
        }
        while (1) {
            A081965_ensure_used((size_t)A081965_first_free);
            if (A081965_used[A081965_first_free]) ++A081965_first_free;
            else break;
        }
        ++A081965_rows;
        A081965_last[A081965_rows] = lastv;
    }
    return (seq_t)A081965_last[need];
}
