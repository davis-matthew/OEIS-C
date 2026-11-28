/*
 * A274398  Numerators of 1/2 + sum(chi(p)^(4*n / (p-1))/p) where the sum is
 *          over primes p of the form 4k+1 such that p-1 divides 4*n and the
 *          numbers chi(p) are given by A002172.
 * https://oeis.org/A274398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = P + 2*Sum_{p} (P/p)*chi(p)^(4n/(p-1)), where the sum is
 *            over primes p == 1 (mod 4) with (p-1) | 4n, P = Product of those
 *            p, chi = A002172 (numerator of 1/2 + Sum chi(p)^(4n/(p-1))/p
 *            over denominator 2P = A047817(n), already in lowest terms)
 * Range:     i8 n <= 3, i16 n <= 8, i32 n <= 17, i64 n <= 44, i128 n <= 104,
 *            big any n
 * Validated: full, pass, 3239 terms through n = 3239 (2026-11-26)
 * Helpers:   is_prime_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"

static long long a274398_chi(uint64_t p)
{
    uint64_t i;
    for (i = 1; i * i < p; i += 2) {
        uint64_t rem = p - i * i;
        uint64_t j = isqrt_u64(rem);
        if (j * j == rem) {
            long long r = 2 * (long long)i;
            if ((i + j) % 4 != 1) r = -r;
            return r;
        }
    }
    return 0;
}

static seq_t a274398_pow(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) {
        if (e & 1) r = r * b;
        e >>= 1;
        if (e) b = b * b;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t N4 = 4 * (uint64_t)n, d;
    uint64_t *ps, *es;
    size_t np = 0, cap = 64, i, j;
    seq_t total = 0, P = 1;

    if (n < 1) return 0;
    ps = (uint64_t *)malloc(cap * sizeof(uint64_t));
    es = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (d = 4; d <= N4; d += 4) {
        if (N4 % d == 0 && is_prime_u64(d + 1)) {
            if (np == cap) {
                cap *= 2;
                ps = (uint64_t *)realloc(ps, cap * sizeof(uint64_t));
                es = (uint64_t *)realloc(es, cap * sizeof(uint64_t));
            }
            ps[np] = d + 1;
            es[np] = N4 / d;
            np++;
        }
    }
    for (i = 0; i < np; i++) {
        seq_t prod = 1;
        seq_t c = (seq_t)a274398_chi(ps[i]);
        for (j = 0; j < np; j++)
            if (j != i) prod = prod * (seq_t)ps[j];
        total += prod * a274398_pow(c, es[i]);
    }
    total = total * 2;
    for (i = 0; i < np; i++) P = P * (seq_t)ps[i];
    total += P;
    free(ps);
    free(es);
    return total;
}
