/*
 * A173696  a(n) = ceiling(A117791(n)/2).
 * https://oeis.org/A173696
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = ceiling(A117791(n)/2), where A117791(n) = A117791(n-1) +
 *            A117791(n-2) - A117791(n-4) + A117791(n-6), with A117791(0..5) =
 *            1, 1, 2, 3, 4, 6. The code tracks h = ceiling(A117791/2) and the
 *            parity p of A117791 directly, so the result stays exact whenever
 *            a(n) fits in seq_t
 * Range:     u8 n <= 15, u16 n <= 29, u32 n <= 56, u64 n <= 111,
 *            u128 n <= 220, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const int ph[6] = {1, 1, 1, 2, 2, 3};
    static const int pp[6] = {1, 1, 0, 1, 0, 0};
    if (n < 6) return (seq_t)ph[(int)n];

    seq_t h[6];
    int p[6];
    for (int i = 0; i < 6; i++) { h[i] = (seq_t)ph[i]; p[i] = pp[i]; }

    /* h[k] holds index i-1-k style window: h[5] is newest */
    for (idx_t i = 6; i <= n; i++) {
        /* newest = h[5] (i-1), h[4] (i-2), h[2] (i-4), h[0] (i-6) */
        seq_t S = h[5] + h[4] + h[0] - h[2];
        int q = p[5] + p[4] - p[2] + p[0];
        seq_t nh;
        if (q < 0) nh = S + 1;
        else nh = S - (seq_t)(q / 2);
        int np = q & 1;
        for (int k = 0; k < 5; k++) { h[k] = h[k + 1]; p[k] = p[k + 1]; }
        h[5] = nh;
        p[5] = np;
    }
    return h[5];
}
