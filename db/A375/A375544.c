/*
 * A375544  a(n) = Sum_{1..n+1} (-1)^(n-k) A375825(n, k).
 * https://oeis.org/A375544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} (-1)^(n-k) * E(n,k), where E(n,.) is the
 *            Eytzinger layout of 1..n (A375825 row n); a(0) = 0
 * Range:     i8 n <= 42, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static void A375544_rec(idx_t R, idx_t idx, idx_t par, seq_t *counter, seq_t *sum)
{
    if (idx > R) return;
    A375544_rec(R, idx * 2, par, counter, sum);
    (*counter)++;
    /* sign is (-1)^(n-idx): positive when idx has the same parity as n */
    if (((idx ^ par) & 1) == 0) *sum += *counter;
    else *sum -= *counter;
    A375544_rec(R, idx * 2 + 1, par, counter, sum);
}

seq_t a(idx_t n)
{
    seq_t counter = 0;
    seq_t sum = 0;
    if (n == 0) return sum;
    A375544_rec(n, 1, n, &counter, &sum);
    return sum;
}
