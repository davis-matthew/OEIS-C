/*
 * A256141  Square array read by antidiagonals upwards: T(n,k), n>=0, k>=0, in
 *          which row n lists the partial sums of the n-th row of the square
 *          array of A256140.
 * https://oeis.org/A256141
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..k} n^A000120(j) (partial sums of row n of
 *            A256140, with 0^0 = 1), read by antidiagonals upwards: a(m) =
 *            T(d-i, i) where m = d*(d+1)/2 + i, 0 <= i <= d
 * Range:     u8 n <= 97, u16 n <= 479, u32 n <= 5418, u64 n <= 11324,
 *            u128 n <= 11324, big any n
 * Validated: full, pass, 11325 terms through n = 11324 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= m) ++d;
    uint64_t i = m - d * (d + 1) / 2;   /* column k */
    uint64_t row = d - i;               /* row n */

    uint64_t cnt[66];
    for (int p = 0; p < 66; ++p) cnt[p] = 0;
    for (uint64_t j = 0; j <= i; ++j) {
        uint64_t t = j;
        int pc = 0;
        while (t) { pc++; t &= t - 1; }
        cnt[pc]++;
    }

    seq_t base = (seq_t)row;
    seq_t pw = (seq_t)1;
    seq_t result = (seq_t)0;
    for (int p = 0; p < 66; ++p) {
        if (cnt[p])
            result += (seq_t)cnt[p] * pw;
        pw *= base;
    }
    return result;
}
