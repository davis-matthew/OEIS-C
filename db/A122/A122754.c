/*
 * A122754  a(n) = 10*n - A101306(n).
 * https://oeis.org/A122754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = 10*n - A101306(n), where A101306(n) = Sum_{i=1..n}
 *            (prime(i) mod 10); computed with a sieve
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

static uint64_t A122754_upper_bound(idx_t n)
{
    if (n < 6) return 15;
    double nn = (double)n;
    double bound = nn * (log(nn) + log(log(nn)));
    return (uint64_t)(bound + 10.0);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    uint64_t upper = A122754_upper_bound(n);
    unsigned char *sieve = (unsigned char *)malloc((size_t)upper + 1);
    if (!sieve)
        return (seq_t)0;

    for (uint64_t i = 0; i <= upper; ++i)
        sieve[i] = 1;
    sieve[0] = 0;
    sieve[1] = 0;

    for (uint64_t i = 2; i * i <= upper; ++i) {
        if (sieve[i]) {
            for (uint64_t j = i * i; j <= upper; j += i)
                sieve[j] = 0;
        }
    }

    idx_t count = 0;
    seq_t sum = (seq_t)0;
    for (uint64_t i = 2; i <= upper && count < n; ++i) {
        if (sieve[i]) {
            ++count;
            sum += (seq_t)(i % 10);
        }
    }

    free(sieve);
    return (seq_t)n * 10 - sum;
}
