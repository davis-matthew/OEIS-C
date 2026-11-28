/*
 * A375526  a(n) = denominator of Sum_{i=1..n} 1/A031216(i).
 * https://oeis.org/A375526
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of Sum_{i=1..n} 1/A031216(i), where
 *            A031216(i) is prime(i) with its decimal digits read in base 11
 *            (exact fraction summation with gcd reduction)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 15, u64 n <= 24, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 882 terms through n = 882 (2026-11-26)
 * Helpers:   gcd, mem, sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/sieve_first_n_primes.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A031216_a(idx_t n)
{
    static uint32_t *primes = NULL;
    static size_t primes_cnt = 0;

    if (n == 0) {
        return (seq_t)0;
    }
    if (primes_cnt < (size_t)n) {
        if (primes) {
            free(primes);
            primes = NULL;
            primes_cnt = 0;
        }
        sieve_first_n_primes(n, &primes, &primes_cnt);
    }
    uint32_t prime = primes[n - 1];
    int digits[20];
    size_t dcount = 0;
    uint32_t tmp = prime;
    while (tmp > 0) {
        digits[dcount++] = (int)(tmp % 10);
        tmp /= 10;
    }
    if (dcount == 0) {
        digits[dcount++] = 0;
    }
    seq_t value = 0;
    for (size_t i = dcount; i > 0; --i) {
        value = value * 11 + (seq_t)digits[i - 1];
    }
    return value;
}

seq_t a(idx_t n)
{
    static idx_t cnt = 0;
    static seq_t N = 0;
    static seq_t D = 1;

    if (n == 0) {
        return (seq_t)0;
    }
    /* fill the prime cache once for the largest index needed */
    (void)A031216_a(n);

    if (n < cnt || cnt == 0) {
        cnt = 0;
        N = 0;
        D = 1;
    }
    while (cnt < n) {
        idx_t i = cnt + 1;
        seq_t v = A031216_a(i);
        seq_t g = gcd(D, v);
        seq_t vg = v / g;
        seq_t nn = N * vg + D / g;
        seq_t dd = D * vg;
        seq_t h = gcd(nn, dd);
        if (h > 1) {
            nn /= h;
            dd /= h;
        }
        N = nn;
        D = dd;
        cnt = i;
    }
    return D;
}
