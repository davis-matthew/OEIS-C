/*
 * A377279  Number of fixed points of f(k) = floor(k^2 / n) mod n^2.
 * https://oeis.org/A377279
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in [0, n^2) with floor(k^2/n) mod n^2 = k,
 *            counted directly
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* direct count over 0 <= k < n^2 (the old incremental scheme miscounted:
   a(693) = 9, not 10) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m, k;
    seq_t c = 0;
    if (N == 0) return (seq_t)0;
    m = N * N;
    for (k = 0; k < m; k++)
        if ((uint64_t)(((unsigned __int128)k * k / N) % m) == k) c++;
    return c;
}
