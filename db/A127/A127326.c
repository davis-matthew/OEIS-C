/*
 * A127326  Hypertetrahedron with T(W,X,Y,Z) = X - Y.
 * https://oeis.org/A127326
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A127322(n) - A127323(n) = X - Y, where n = C(W+3,4) +
 *            C(X+2,3) + C(Y+1,2) + Z with W>=X>=Y>=Z>=0 (combinatorial number
 *            system; X-Y = j-k-1 for n = C(i,4)+C(j,3)+C(k,2)+l)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127326_c4(idx_t x) {
    if (x < 4) return 0;
    return (seq_t)x * (x - 1) * (x - 2) * (x - 3) / 24;
}

static seq_t A127326_c3(idx_t x) {
    if (x < 3) return 0;
    return (seq_t)x * (x - 1) * (x - 2) / 6;
}

static seq_t A127326_c2(idx_t x) {
    if (x < 2) return 0;
    return (seq_t)x * (x - 1) / 2;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    idx_t i = 3;
    while (A127326_c4(i + 1) <= N) ++i;
    seq_t rem = N - A127326_c4(i);

    idx_t j = 2;
    while (j + 1 < i && A127326_c3(j + 1) <= rem) ++j;
    seq_t rem2 = rem - A127326_c3(j);

    idx_t k = 1;
    while (k + 1 < j && A127326_c2(k + 1) <= rem2) ++k;

    return (seq_t)(j - k - 1);
}
