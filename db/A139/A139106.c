/*
 * A139106  Bisection of A139101.
 * https://oeis.org/A139106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base, less
 * Formula:   a(n) = A139101(2n); decimal digits d_i for i = 1..p_{2n}-1, d_i
 *            = 0 if i is prime, else 1 (sieve)
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 2, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t m = 2 * n;
    size_t limit = 15;
    if (m >= 6) {
        double nn = (double)m;
        limit = (size_t)(nn * (log(nn) + log(log(nn))) + 3.0);
    }
    char *sieve = NULL;
    size_t pn = 0;
    while (true) {
        sieve = (char *)malloc(limit + 1);
        if (!sieve) exit(EXIT_FAILURE);
        for (size_t i = 0; i <= limit; ++i) sieve[i] = 1;
        sieve[0] = 0;
        sieve[1] = 0;
        for (size_t p = 2; p * p <= limit; ++p)
            if (sieve[p])
                for (size_t j = p * p; j <= limit; j += p) sieve[j] = 0;
        idx_t cnt = 0;
        for (size_t i = 2; i <= limit; ++i) {
            if (sieve[i]) {
                ++cnt;
                if (cnt == m) { pn = i; break; }
            }
        }
        if (pn) break;
        free(sieve);
        limit *= 2;
    }
    seq_t result = 0;
    for (size_t i = 1; i < pn; ++i) {
        result = result * 10 + (sieve[i] ? 0 : 1);
    }
    free(sieve);
    return result;
}
