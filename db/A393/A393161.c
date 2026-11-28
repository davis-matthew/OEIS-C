/*
 * A393161  A sequence constructed by greedily sampling the Hermite
 *          distribution, with both parameters as 1, to minimize ratio
 *          discrepancy. The distribution indexing is adjusted to be strictly
 *          decreasing and support all positive integers.
 * https://oeis.org/A393161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   D'Hondt apportionment for p(k) proportional to S(k) =
 *            sum_{i=0..ceil(k/2)} 1/(i! (k+1-2i)!): a(n) = the k minimizing
 *            (c(k)+1)/S(k), c(k) = count of k among a(1..n-1), ties to the
 *            smaller k; compared exactly with S(k) as a reduced fraction
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-24)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* The old code compared the ratios in long double and resolved exact ties
   wrongly (a(383), a(384) swapped). Here S(k) = N(k)/D(k) in lowest terms
   (k <= 30, so D(k) | (k+1)! < 2^113), and (c1+1) D1 N2 is compared with
   (c2+1) D2 N1 in 32-bit limbs. p(k) falls off like 1/k!, so k stays tiny. */
#define A393161_K 30

static unsigned __int128 A393161_N[A393161_K + 2], A393161_D[A393161_K + 2];
static uint64_t A393161_c[A393161_K + 2];
static seq_t *A393161_v = NULL;
static uint64_t A393161_len = 0, A393161_cap = 0;
static int A393161_top = 0;                 /* largest k used so far */

static unsigned __int128 A393161_gcd(unsigned __int128 x, unsigned __int128 y)
{
    while (y) { unsigned __int128 t = x % y; x = y; y = t; }
    return x;
}

static void A393161_init(void)
{
    int k, i;
    for (k = 1; k <= A393161_K; k++) {
        unsigned __int128 F = 1, T = 0, g;
        for (i = 2; i <= k + 1; i++) F *= (unsigned)i;          /* (k+1)! */
        for (i = 0; 2 * i <= k + 1; i++) {                      /* (k+1)!/(i!(k+1-2i)!) */
            unsigned __int128 t = 1;
            int j;
            for (j = k + 2 - 2 * i; j <= k + 1; j++) t *= (unsigned)j;   /* (k+1)!/(k+1-2i)! */
            for (j = 2; j <= i; j++) t /= (unsigned)j;
            T += t;
        }
        g = A393161_gcd(T, F);
        A393161_N[k] = T / g;
        A393161_D[k] = F / g;
    }
}

/* product of a u64 and two u128 as little-endian 32-bit limbs (10 limbs) */
static void A393161_prod(uint64_t c, unsigned __int128 x, unsigned __int128 y, uint32_t *r)
{
    uint32_t u[4], w[4];
int i, j;
    for (i = 0; i < 4; i++) { u[i] = (uint32_t)(x >> (32 * i)); w[i] = (uint32_t)(y >> (32 * i)); }
    uint32_t xy[8] = {0};
    for (i = 0; i < 4; i++) {
        uint64_t cr = 0;
        for (j = 0; j < 4; j++) {
            uint64_t t = (uint64_t)u[i] * w[j] + xy[i + j] + cr;
            xy[i + j] = (uint32_t)t; cr = t >> 32;
        }
        xy[i + 4] = (uint32_t)cr;
    }
    uint32_t cc[2] = {(uint32_t)c, (uint32_t)(c >> 32)};
    for (i = 0; i < 10; i++) r[i] = 0;
    for (i = 0; i < 2; i++) {
        uint64_t cr = 0;
        for (j = 0; j < 8; j++) {
            uint64_t t = (uint64_t)cc[i] * xy[j] + r[i + j] + cr;
            r[i + j] = (uint32_t)t; cr = t >> 32;
        }
        for (j = i + 8; cr && j < 10; j++) {
            uint64_t t = (uint64_t)r[j] + cr;
            r[j] = (uint32_t)t; cr = t >> 32;
        }
    }
}

/* ratio of k1 < ratio of k2 ? */
static int A393161_less(int k1, int k2)
{
    uint32_t L[10], R[10];
    int i;
    A393161_prod(A393161_c[k1] + 1, A393161_D[k1], A393161_N[k2], L);
    A393161_prod(A393161_c[k2] + 1, A393161_D[k2], A393161_N[k1], R);
    for (i = 9; i >= 0; i--)
        if (L[i] != R[i]) return L[i] < R[i];
    return 0;
}

seq_t a(idx_t n)
{
    if (A393161_v == NULL) {
        A393161_init();
        A393161_cap = 1024;
        A393161_v = mem_new(seq_t, A393161_cap);
    }
    while (A393161_len < (uint64_t)n) {
        int k, lim = A393161_top + 1, best = 1;
        if (lim > A393161_K) lim = A393161_K;
        for (k = 2; k <= lim; k++)
            if (A393161_less(k, best)) best = k;
        A393161_c[best]++;
        if (best > A393161_top) A393161_top = best;
        if (A393161_len == A393161_cap) {
            A393161_cap *= 2;
            A393161_v = mem_resize(seq_t, A393161_v, A393161_cap);
        }
        A393161_v[A393161_len++] = (seq_t)best;
    }
    return A393161_v[n - 1];
}
