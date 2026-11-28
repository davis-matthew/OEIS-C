/*
 * A165705  Range and record values of A165704.
 * https://oeis.org/A165705
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = A165704(0) = 1; for n>1, a(n) = A165704(h(n-1)) where
 *            h(k) is the k-th 5-smooth number (A051037); A165704(n) =
 *            A165704([n/2]) + A165704([n/3]) + A165704([n/5]), A165704(0) =
 *            1. Computed over the chain m/d for 5-smooth d <= m = h(n-1),
 *            where m/d are exactly the arguments needed
 * Range:     u8 n <= 36, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t k = (size_t)(n - 1);

    seq_t *H = mem_new(seq_t, k);
    seq_t *F = mem_new(seq_t, k);

    /* Hamming numbers */
    size_t i2 = 0, i3 = 0, i5 = 0;
    H[0] = (seq_t)1;
    for (size_t c = 1; c < k; ++c) {
        seq_t n2 = H[i2] * (seq_t)2;
        seq_t n3 = H[i3] * (seq_t)3;
        seq_t n5 = H[i5] * (seq_t)5;
        seq_t nx = n2;
        if (n3 < nx) nx = n3;
        if (n5 < nx) nx = n5;
        H[c] = nx;
        if (nx == n2) i2++;
        if (nx == n3) i3++;
        if (nx == n5) i5++;
    }

    seq_t m = H[k - 1];

    /* F[i] = A165704(m / H[i]) */
    for (size_t ii = k; ii-- > 0; ) {
        seq_t sum = 0;
        for (int t = 0; t < 3; ++t) {
            seq_t p = (t == 0) ? (seq_t)2 : (t == 1) ? (seq_t)3 : (seq_t)5;
            if (H[ii] <= m / p) {
                seq_t target = H[ii] * p;
                size_t lo = ii + 1, hi = k - 1;
                while (lo < hi) {
                    size_t mid = lo + (hi - lo) / 2;
                    if (H[mid] < target) lo = mid + 1;
                    else hi = mid;
                }
                sum += F[lo];
            } else {
                sum += (seq_t)1;
            }
        }
        F[ii] = sum;
    }

    seq_t res = F[0];
    mem_free(H);
    mem_free(F);
    return res;
}
