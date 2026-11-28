/*
 * A309431  a(n) = Sum_{k=2..p} (-1)^k * A240236(p, k), where p is n-th prime.
 * https://oeis.org/A309431
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = Sum_{k=2..p} (-1)^k * A240236(p,k), p = prime(n);
 *            A240236(p,k) = digit sum of p in base k
 * Range:     i8 n <= 38, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A309431_nth_prime(idx_t n)
{
    uint64_t lim = 128;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        idx_t cnt = 0;
        if (!comp)
            return 0;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (cnt == n) {
                    free(comp);
                    return i;
                }
            }
        }
        free(comp);
        lim *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t p, k;
    seq_t total = 0;
    if (n < 1)
        return 0;
    p = A309431_nth_prime(n);
    for (k = 2; k <= p; k++) {
        uint64_t v = p, s = 0;
        while (v > 0) {
            s += v % k;
            v /= k;
        }
        if (k & 1)
            total -= (seq_t)s;
        else
            total += (seq_t)s;
    }
    return total;
}
