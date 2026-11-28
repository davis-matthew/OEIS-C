/*
 * A165587  Partial sums of A165586.
 * https://oeis.org/A165587
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} A165586(k), where A165586(k) = Legendre
 *            symbol (k/514229); computed by a prefix-sum table, using period
 *            514229 (the sum over a full period is 0)
 * Range:     i8 n <= 17835, i16 n <= 514229, i32 n <= 514229, i64 n <= 514229,
 *            i128 n <= 514229, big any n
 * Validated: full, pass, 514230 terms through n = 514229 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A165587_P 514229u

static int A165587_pre[A165587_P];
static bool A165587_ready = false;

static void A165587_build(void)
{
    unsigned char *qr = (unsigned char *)calloc(A165587_P, 1);
    uint64_t i;
    for (i = 1; i < A165587_P; i++)
        qr[(i * i) % A165587_P] = 1;
    A165587_pre[0] = 0;
    for (i = 1; i < A165587_P; i++)
        A165587_pre[i] = A165587_pre[i - 1] + (qr[i] ? 1 : -1);
    free(qr);
    A165587_ready = true;
}

seq_t a(idx_t n)
{
    if (!A165587_ready)
        A165587_build();
    return (seq_t)A165587_pre[n % A165587_P];
}
