/*
 * A193214  Primes in A007066.
 * https://oeis.org/A193214
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p of the form 1 + ceiling((k-1)*phi^2)
 *            (A007066 ∩ A000040); found by scanning k = 2,3,... and testing
 *            primality
 * Range:     u8 n <= 15, u16 n <= 2501, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static uint64_t *A193214_t = NULL;
static size_t A193214_cnt = 0, A193214_cap = 0;
static uint64_t A193214_m = 1;

static int A193214_isprime(uint64_t p)
{
    uint64_t d;
    if (p < 2) return 0;
    if (p < 4) return 1;
    if (p % 2 == 0) return 0;
    for (d = 3; d * d <= p; d += 2)
        if (p % d == 0) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A193214_cnt < (size_t)n) {
        uint64_t m = A193214_m++;
        uint64_t f = (m + isqrt_u64(5 * m * m)) / 2 + m;
        uint64_t v = f + 2;
        if (A193214_isprime(v)) {
            if (A193214_cnt == A193214_cap) {
                size_t nc = A193214_cap ? A193214_cap * 2 : 1024;
                uint64_t *np = (uint64_t *)realloc(A193214_t, nc * sizeof(uint64_t));
                if (!np) return (seq_t)0;
                A193214_t = np;
                A193214_cap = nc;
            }
            A193214_t[A193214_cnt++] = v;
        }
    }
    return (seq_t)A193214_t[n - 1];
}
