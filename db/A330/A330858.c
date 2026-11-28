/*
 * A330858  Triangle read by rows: T(n,k) is the number of permutations in S_n
 *          for which all cycles have length <= k.
 * https://oeis.org/A330858
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = n! for n <= k, else n T(n-1,k) - (n-1)_k T(n-k-1,k) ((x)_k falling factorial);
 *            rows n >= 1, k = 1..n (products and sums only)
 * Range:     u8 n <= 17, u16 n <= 39, u32 n <= 87, u64 n <= 220,
 *            u128 n <= 605, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;
    seq_t *T = mem_new(seq_t, n + 1);
    T[0] = 1;
    for (uint64_t m = 1; m <= n; m++) {
        if (m <= k) { T[m] = T[m - 1] * (seq_t)m; continue; }
        seq_t ff = 1;
        for (uint64_t i = 0; i < k; i++) ff *= (seq_t)(m - 1 - i);
        T[m] = (seq_t)m * T[m - 1] - ff * T[m - k - 1];
    }
    seq_t v = T[n];
    mem_free(T);
    return v;
}
