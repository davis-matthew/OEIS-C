/*
 * A183060  Number of "ON" cells at n-th stage in a simple 2-dimensional
 *          cellular automaton (see Comments for precise definition).
 * https://oeis.org/A183060
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + 2*Sum_{k=1..n-1} 3^(popcount(k)-1) for n >= 1, a(0) =
 *            0 (equivalently a(n) = n + (A147562(n)-1)/2)
 * Range:     u8 n <= 22, u16 n <= 375, u32 n <= 2500, u64 n <= 2500,
 *            u128 n <= 2500, big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    seq_t p3[65];
    p3[0] = (seq_t)1;
    for (int i = 1; i < 65; ++i) p3[i] = p3[i - 1] * (seq_t)3;

    seq_t s = (seq_t)0;
    for (idx_t k = 1; k < n; ++k) {
        int pc = __builtin_popcountll((unsigned long long)k);
        s += p3[pc - 1];
    }
    return (seq_t)n + (seq_t)2 * s;
}
