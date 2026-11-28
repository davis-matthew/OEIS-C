/*
 * A163337  Inverse permutation to A163336.
 * https://oeis.org/A163337
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(x+y) + y, T(r)=r(r+1)/2, where (x,y) is the n-th point
 *            of the base-3 Peano curve (digits of n in base 3 split into x/y
 *            digits, with reflections by digit parity); this is the inverse
 *            of A163336
 * Range:     u8 n <= 97, u16 n <= 6560, u32 n <= 6560, u64 n <= 6560,
 *            u128 n <= 6560, big any n
 * Validated: full, pass, 6561 terms through n = 6560 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    int d[48];
    int L = 0;
    uint64_t t = (uint64_t)n;
    while (t > 0) {
        d[L++] = (int)(t % 3);
        t /= 3;
    }
    if (L & 1) {
        d[L++] = 0;
    }
    seq_t x = 0, y = 0;
    int px = 0, py = 0;
    for (int p = L / 2 - 1; p >= 0; p--) {
        int ta = d[2 * p + 1];
        int tb = d[2 * p];
        int xd = (py & 1) ? 2 - ta : ta;
        px += ta;
        int yd = (px & 1) ? 2 - tb : tb;
        py += tb;
        x = x * 3 + (seq_t)xd;
        y = y * 3 + (seq_t)yd;
    }
    seq_t r = x + y;
    return r * (r + 1) / 2 + y;
}
