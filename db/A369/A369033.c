/*
 * A369033  LCM-transform of permutation A241916.
 * https://oeis.org/A369033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = A014963(A241916(n)); A241916(n) has exactly one prime factor iff
 *            n = 2^e (then 2) or n = 2^e * p with p an odd prime (then p), else a(n) = 1
 * Range:     u8 n <= 256, u16 n <= 65536, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* A241916 sends 2^e1 * ... * p_k^ek to 2^(ek-1) * (reversed middle exponents) * p_k^(e1+1),
   so its only prime factor is p_k exactly when ek = 1 and n has no odd prime
   factor other than p_k */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 1) return 1;
    while ((m & 1) == 0) m >>= 1;
    if (m == 1) return 2;
    for (uint64_t d = 3; d <= m / d; d += 2)
        if (m % d == 0) return 1;
    return (seq_t)m;
}
