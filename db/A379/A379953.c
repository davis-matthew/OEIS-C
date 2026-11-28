/*
 * A379953  Largest k >= 0 such that (n*k)^3/(n^3+k^3) is an integer.
 * https://oeis.org/A379953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest k >= 0 with (n^3 + k^3) | n^6, found over the
 *            divisors of n^6
 * Range:     u8 n <= 56, u16 n <= 2127, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (nk)^3/(n^3+k^3) = n^3 - n^6/(n^3+k^3), an integer iff (n^3+k^3) | n^6; so k
   is largest with D - n^3 = k^3 for a divisor D > n^3 of n^6 (k = 0 always
   works). The divisors are enumerated in 128 bits. (The old code tried only
   k = n t and missed, e.g., a(231) = 616.) */
typedef unsigned __int128 A379953_u;

static uint64_t A379953_icbrt(A379953_u x)
{
    uint64_t r = 0;
    int b;
    for (b = 42; b >= 0; b--) {
        uint64_t c = r | ((uint64_t)1 << b);
        if ((A379953_u)c * c * c <= x) r = c;
    }
    return r;
}

static uint64_t A379953_P[64], A379953_E[64], A379953_best;
static int A379953_np;
static A379953_u A379953_n3;

static void A379953_walk(int i, A379953_u d)
{
    uint64_t f;
    if (i == A379953_np) {
        if (d > A379953_n3) {
            A379953_u c = d - A379953_n3;
            uint64_t k = A379953_icbrt(c);
            if ((A379953_u)k * k * k == c && k > A379953_best) A379953_best = k;
        }
        return;
    }
    for (f = 0; f <= 6 * A379953_E[i]; f++) {
        A379953_walk(i + 1, d);
        d *= A379953_P[i];
    }
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p;
    if (m == 0) return (seq_t)0;
    A379953_np = 0;
    for (p = 2; p * p <= m; p++)
        if (m % p == 0) { A379953_P[A379953_np] = p; A379953_E[A379953_np] = 0; while (m % p == 0) { m /= p; A379953_E[A379953_np]++; } A379953_np++; }
    if (m > 1) { A379953_P[A379953_np] = m; A379953_E[A379953_np] = 1; A379953_np++; }
    A379953_n3 = (A379953_u)n * n * n;
    A379953_best = 0;
    A379953_walk(0, 1);
    return (seq_t)A379953_best;
}
