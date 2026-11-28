/*
 * A058979  Number of numbers m such that phi(m) = 4n.
 * https://oeis.org/A058979
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of m with phi(m) = 4n, counted exactly by an
 *            inverse-totient recursion over primes p with (p-1) | 4n
 * Range:     u8 n <= 6479, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Exact inverse totient: m = prod p^e has phi(m) = prod p^(e-1) (p-1), so
   the solutions of phi(m) = N are found by choosing, over primes p with
   (p-1) | N in increasing order, the factors p^(e-1)(p-1) that multiply to
   N. Counted by recursion; no table limit (the old code sieved phi up to a
   fixed bound and missed the largest m, which can exceed 4N by far). */
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *INV_p = NULL;   /* primes p with (p-1) | N, increasing */
static size_t INV_np = 0;

static int INV_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void INV_primes(uint64_t N)
{
    uint64_t d;
    size_t cap = 64;
    INV_np = 0;
    free(INV_p);
    INV_p = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!INV_p) exit(EXIT_FAILURE);
    for (d = 1; d * d <= N; d++) {
        if (N % d) continue;
        uint64_t ds[2] = {d, N / d};
        int k;
        for (k = 0; k < (d * d == N ? 1 : 2); k++) {
            if (is_prime_u64(ds[k] + 1)) {
                if (INV_np == cap) {
                    cap *= 2;
                    INV_p = (uint64_t *)realloc(INV_p, cap * sizeof(uint64_t));
                    if (!INV_p) exit(EXIT_FAILURE);
                }
                INV_p[INV_np++] = ds[k] + 1;
            }
        }
    }
    qsort(INV_p, INV_np, sizeof(uint64_t), INV_cmp);
}

/* number of ways to write N as a product of p^(e-1)(p-1) over distinct
   primes INV_p[i..], in increasing order (m = 1 for the empty product) */
static uint64_t INV_count(uint64_t N, size_t i)
{
    uint64_t c = (N == 1) ? 1 : 0;
    for (; i < INV_np; i++) {
        uint64_t p = INV_p[i], f = p - 1;
        if (f > N) break;
        if (N % f) continue;
        for (;;) {
            c += INV_count(N / f, i + 1);
            if ((N / f) % p) break;
            f *= p;
        }
    }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t N = 4 * (uint64_t)n;
    if (n < 1) return (seq_t)0;
    INV_primes(N);
    return (seq_t)INV_count(N, 0);
}
