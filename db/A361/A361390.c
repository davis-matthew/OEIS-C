/*
 * A361390  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals
 *          downwards, where T(n,k) is carryless n^k base 10.
 * https://oeis.org/A361390
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, base
 * Formula:   T(i,j) = carryless (digitwise mod 10) i^j in base 10, read by
 *            antidiagonals d = i + j, i = 0..d
 * Range:     u8 n <= 100, u16 n <= 129, u32 n <= 219, u64 n <= 474,
 *            u128 n <= 1234, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* the power is formed on digit arrays (no size limit) and only the final
   digits are folded into seq_t (exact in the big build, mod 2^w otherwise) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, d = 0;
    while ((d + 1) * (d + 2) / 2 <= N) d++;
    uint64_t i = N - d * (d + 1) / 2, j = d - i;
    if (j == 0) return (seq_t)1;
    if (i == 0) return (seq_t)0;
    unsigned char bd[24];
    int lb = 0;
    for (uint64_t t = i; t; t /= 10) bd[lb++] = (unsigned char)(t % 10);
    size_t cap = (size_t)lb * j + 2, lr = 1, ln;
    unsigned char *r = (unsigned char *)calloc(cap, 1), *nx = (unsigned char *)calloc(cap, 1);
    r[0] = 1;
    for (uint64_t e = 0; e < j; e++) {
        ln = lr + (size_t)lb - 1;
        for (size_t k = 0; k < ln; k++) nx[k] = 0;
        for (size_t x = 0; x < lr; x++)
            for (int y = 0; y < lb; y++) nx[x + y] = (unsigned char)((nx[x + y] + r[x] * bd[y]) % 10);
        unsigned char *t = r; r = nx; nx = t;
        lr = ln;
    }
    while (lr > 1 && r[lr - 1] == 0) lr--;
    seq_t v = 0;
    for (size_t k = lr; k-- > 0;) v = v * (seq_t)10 + (seq_t)r[k];
    free(r); free(nx);
    return v;
}
