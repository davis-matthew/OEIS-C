/*
 * A165482  Partial sums of A165481.
 * https://oeis.org/A165482
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} Legendre(k,28657); period 28657 since the
 *            full-period sum is 0
 * Range:     i8 n <= 28657, i16 n <= 28657, i32 n <= 28657, i64 n <= 28657,
 *            i128 n <= 28657, big any n
 * Validated: full, pass, 28658 terms through n = 28657 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A165482_P 28657u

static int16_t A165482_pref[A165482_P];
static bool A165482_ready = false;

static void A165482_build(void)
{
    static unsigned char qr[A165482_P];
    unsigned k;
    int s = 0;
    for (k = 0; k < A165482_P; k++) qr[k] = 0;
    for (k = 1; k <= (A165482_P - 1) / 2; k++)
        qr[(uint64_t)k * k % A165482_P] = 1;
    A165482_pref[0] = 0;
    for (k = 1; k < A165482_P; k++) {
        s += qr[k] ? 1 : -1;
        A165482_pref[k] = (int16_t)s;
    }
    A165482_ready = true;
}

seq_t a(idx_t n)
{
    if (!A165482_ready) A165482_build();
    return (seq_t)A165482_pref[(unsigned)(n % A165482_P)];
}
