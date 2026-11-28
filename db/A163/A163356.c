/*
 * A163356  Inverse permutation to A163355, related to Hilbert's curve in N x
 *          N grid.
 * https://oeis.org/A163356
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; for d=1,2,3: a(d*4^i+r) = (((2+(i mod 2))^d mod
 *            5)-1)*4^i + (d==3 ? A024036(i) - a(r) : A057300(a(r))), 0<=r<4^i
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65535, u64 n <= 65535,
 *            u128 n <= 65535, big any n
 * Validated: full, pass, 65536 terms through n = 65535 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A057300_swap(seq_t x)
{
    /* swap digits 1 <-> 2 in base 4 */
    seq_t res = 0;
    seq_t mult = 1;
    while (x > 0) {
        int dg = (int)(x % 4);
        int m = (dg == 1) ? 2 : (dg == 2) ? 1 : dg;
        res += mult * (seq_t)m;
        mult *= 4;
        x /= 4;
    }
    return res;
}

static seq_t hilbert_inv(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t p = 1;
    int i = 0;
    while (p <= n / 4) { p *= 4; i++; }
    int d = (int)(n / p);
    idx_t r = n % p;
    int base = 2 + (i & 1);
    int pw = 1;
    for (int k = 0; k < d; k++) pw = (pw * base) % 5;
    int m = pw - 1;
    seq_t ar = hilbert_inv(r);
    seq_t part;
    if (d == 3) part = (seq_t)p - 1 - ar;
    else part = A057300_swap(ar);
    return (seq_t)m * (seq_t)p + part;
}

seq_t a(idx_t n)
{
    return hilbert_inv(n);
}
