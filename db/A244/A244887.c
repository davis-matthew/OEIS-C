/*
 * A244887  Third column of triangle in A234950.
 * https://oeis.org/A244887
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A234950(n,2) =
 *            binomial(2n+1,n)*(n-1)*n*(n+1)/((n+3)*(n+4))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 30, u128 n <= 62,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A244887_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t f[4];
    seq_t d[2];
    seq_t nn = (seq_t)n;
    f[0] = binomial(2 * n + 1, n);
    f[1] = nn - 1;
    f[2] = nn;
    f[3] = nn + 1;
    d[0] = nn + 3;
    d[1] = nn + 4;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            seq_t g = A244887_gcd(f[i], d[j]);
            if (g > 1) {
                f[i] /= g;
                d[j] /= g;
            }
        }
    }
    seq_t r = f[0];
    r *= f[1];
    r *= f[2];
    r *= f[3];
    return r;
}
