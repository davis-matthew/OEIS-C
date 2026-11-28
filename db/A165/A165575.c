/*
 * A165575  Partial sums of A165573.
 * https://oeis.org/A165575
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} Legendre(k,257); period 257, so a(n) =
 *            Sum_{k=0..n mod 257} (k|257)
 * Range:     i8 n <= 59881, i16 n <= 59881, i32 n <= 59881, i64 n <= 59881,
 *            i128 n <= 59881, big any n
 * Validated: full, pass, 59882 terms through n = 59881 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int A165575_leg(unsigned k)
{
    if (k % 257 == 0)
        return 0;
    uint32_t r = 1, b = k % 257;
    unsigned e = 128;
    while (e) {
        if (e & 1)
            r = (r * b) % 257;
        b = (b * b) % 257;
        e >>= 1;
    }
    return r == 1 ? 1 : -1;
}

seq_t a(idx_t n)
{
    unsigned m = (unsigned)(n % 257);
    int s = 0;
    for (unsigned k = 1; k <= m; k++)
        s += A165575_leg(k);
    return (seq_t)s;
}
