/*
 * A287419  Positions of 0 in A287418.
 * https://oeis.org/A287419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3*(n-1) + 1 + off(w(n)), where w = A287418 is the fixed
 *            point of 0->012, 1->120, 2->102 (w(1)=0), and off(0)=0,
 *            off(1)=2, off(2)=1 is the index of the 0 in the image of w(n);
 *            w(n) is found from the base-3 digits of n-1
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const int A287420_map[3][3] = {
    { 0, 1, 2 },
    { 1, 2, 0 },
    { 1, 0, 2 }
};

seq_t a(idx_t n)
{
    int digs[48];
    int cnt = 0;
    idx_t m = n - 1;
    while (m > 0) {
        digs[cnt++] = (int)(m % 3);
        m /= 3;
    }
    int s = 0;
    for (int i = cnt - 1; i >= 0; --i)
        s = A287420_map[s][digs[i]];
    int off = (s == 0) ? 0 : (s == 1 ? 2 : 1);
    return (seq_t)(n - 1) * 3 + 1 + (seq_t)off;
}
