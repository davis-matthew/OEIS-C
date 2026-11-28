/*
 * A365196  a(n) is the least k such that 2^k + n is not squarefree.
 * https://oeis.org/A365196
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   least k with 2^k + n not squarefree; each candidate is tested exactly in 128 bits
 *            (trial division by primes below 1000, then full factorization of the cofactor);
 *            spins if no k < 126 works
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

static int A365196_sqfree(fu128 x)
{
    for (unsigned p = 2; p < 1000; p++) {
        int ok = 1;
        for (unsigned d = 2; d * d <= p; d++) if (p % d == 0) { ok = 0; break; }
        if (!ok || x % p) continue;
        x /= p;
        if (x % p == 0) return 0;
    }
    if (x < 1000000) return 1;                  /* no factor below 1000: prime */
    fu128 r = 0;
    for (int b = 63; b >= 0; b--) { fu128 c = r | ((fu128)1 << b); if (c * c <= x) r = c; }
    if (r * r == x) return 0;
    if (fu128_isprime(x)) return 1;
    fu128 pr[128];
    int ex[128];
    int c = factor_u128(x, pr, ex);
    for (int i = 0; i < c; i++) if (ex[i] > 1) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    for (int k = 0; k < 126; k++)
        if (!A365196_sqfree(((fu128)1 << k) + (fu128)(uint64_t)n)) return (seq_t)k;
    for (volatile int spin = 1; spin;) {}
    return 0;
}
