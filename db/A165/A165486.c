/*
 * A165486  Squared version of A165472.
 * https://oeis.org/A165486
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = s*|s| where s = A165472(n) = sum_{i=1}^{n mod 65537}
 *            Legendre(i/65537); period 65537
 * Range:     i8 n <= 133, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

#define A165486_P 65537u

static int A165486_cum[A165486_P];
static bool A165486_init = false;

seq_t a(idx_t n)
{
    if (!A165486_init)
    {
        static bool res[A165486_P];
        for (uint64_t x = 0; x < A165486_P; ++x)
            res[(x * x) % A165486_P] = true;
        A165486_cum[0] = 0;
        for (uint32_t i = 1; i < A165486_P; ++i)
            A165486_cum[i] = A165486_cum[i - 1] + (res[i] ? 1 : -1);
        A165486_init = true;
    }
    int v = A165486_cum[(unsigned)(n % A165486_P)];
    seq_t s = (seq_t)v;
    if (v < 0)
        return -(s * s);
    return s * s;
}
