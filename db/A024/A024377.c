/*
 * A024377  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = (primes).
 * https://oeis.org/A024377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*prime(n+1-i), k = floor((n+1)/2), s(i)
 *            = A023532(i) = 0 if 8i+9 is a perfect square else 1
 * Range:     u8 n <= 17, u16 n <= 187, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t *P_primes = 0;
static size_t P_cnt = 0;

static void P_build(idx_t n)
{
    double dn = (double)n;
    uint64_t limit = 20;
    if (n >= 6) limit = (uint64_t)(dn * (log(dn) + log(log(dn)))) + 10;
    char *comp = (char *)calloc(limit + 1, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(limit / 2 + 10));
    size_t c = 0;
    for (uint64_t i = 2; i <= limit; i++) {
        if (!comp[i]) {
            pr[c++] = i;
            for (uint64_t j = i * i; j <= limit && i <= limit / i; j += i) comp[j] = 1;
        }
    }
    free(comp);
    if (P_primes) free(P_primes);
    P_primes = pr;
    P_cnt = c;
}

static int A023532_s(uint64_t i)
{
    uint64_t v = 8 * i + 9;
    uint64_t r = (uint64_t)sqrt((double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r * r == v ? 0 : 1;
}

seq_t a(idx_t n)
{
    if (P_cnt < (size_t)n) P_build(n < 100 ? 100 : n);
    uint64_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (uint64_t i = 1; i <= k; i++) {
        if (A023532_s(i)) sum += (seq_t)P_primes[n - i];
    }
    return sum;
}
