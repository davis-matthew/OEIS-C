/*
 * A348642  a(n) = Product_{k=1..A003056(n)} prime(k)^T(n,k), with row n of T
 *          = row n of A237591.
 * https://oeis.org/A348642
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Product_{k=1..A003056(n)} prime(k)^T(n,k), T(n,k) =
 *            ceil((n+1)/k-(k+1)/2) - ceil((n+1)/(k+1)-(k+2)/2)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 20, u64 n <= 37, u128 n <= 69,
 *            big any n
 * Validated: full, pass, 1594 terms through n = 1594 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static long long A348642_ceil_div(long long num, long long den)
{
    if (num >= 0)
        return (num + den - 1) / den;
    return num / den;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long len = 0;
    while ((len + 1) * (len + 2) / 2 <= N)
        len++;

    seq_t result = 1;
    long long p = 1;
    for (long long k = 1; k <= len; k++) {
        /* next prime by trial division */
        for (;;) {
            p++;
            int ok = 1;
            for (long long d = 2; d * d <= p; d++) {
                if (p % d == 0) { ok = 0; break; }
            }
            if (ok) break;
        }
        long long numA = 2 * (N + 1) - k * (k + 1);
        long long A = A348642_ceil_div(numA, 2 * k);
        long long numB = 2 * (N + 1) - (k + 1) * (k + 2);
        long long B = A348642_ceil_div(numB, 2 * (k + 1));
        long long t = A - B;
        for (long long j = 0; j < t; j++)
            result *= (seq_t)p;
    }
    return result;
}
