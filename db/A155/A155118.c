/*
 * A155118  Array T(n,k) read by antidiagonals: the k-th term of the n-th
 *          iterated differences of A140429.
 * https://oeis.org/A155118
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   antidiagonals t(n,k): k = 0: Jacobsthal J(n) (J(m) = J(m-1) + 2 J(m-2));
 *            k > 0: 2^(n-k) 3^(k-1)
 * Range:     u8 n <= 32, u16 n <= 87, u32 n <= 272, u64 n <= 943,
 *            u128 n <= 3484, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    if (k == 0) {
        seq_t j0 = 0, j1 = 1;
        for (uint64_t i = 0; i < n; i++) { seq_t t = j1 + (seq_t)2 * j0; j0 = j1; j1 = t; }
        return j0;
    }
    seq_t v = 1;
    for (uint64_t i = 0; i < n - k; i++) v *= (seq_t)2;
    for (uint64_t i = 1; i < k; i++) v *= (seq_t)3;
    return v;
}
