/*
 * A151910  First differences of A001682.
 * https://oeis.org/A151910
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001682(n+1) - A001682(n), where A001682(n) is the n-th k
 *            >= 0 with frac(k*log10(3)) < 1 - 2*log10(3); found by a linear
 *            scan using 36-digit fixed-point arithmetic for log10(3)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    typedef unsigned __int128 u128;
    const u128 S = (u128)1000000000000000000ULL * (u128)1000000000000000000ULL; /* 10^36 */
    const u128 L = (u128)477121254719662437ULL * (u128)1000000000000000000ULL
                 + (u128)295027903255115309ULL;
    const u128 T = S - 2 * L;
    u128 f = 0;
    idx_t count = 0;
    uint64_t first = 0;
    for (uint64_t k = 0; ; k++) {
        if (f < T) {
            count++;
            if (count == n) {
                first = k;
            } else if (count == n + 1) {
                return (seq_t)(k - first);
            }
        }
        f += L;
        if (f >= S) f -= S;
    }
}
