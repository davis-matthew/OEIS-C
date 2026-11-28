/*
 * A052257  Last filtering prime (A052180) of primes p such that next prime is
 *          p+10.
 * https://oeis.org/A052257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A052180(A031928(n)): max least prime factor of the
 *            composites between p and p+10, p = n-th prime with next prime
 *            p+10 (search)
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A052257_gaps = NULL;
static size_t A052257_cnt = 0, A052257_cap = 0;
static uint64_t A052257_cur = 2;

static bool A052257_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static uint64_t A052257_lpf(uint64_t n)
{
    if (n % 2 == 0) return 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return d;
    return n;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A052257_cnt < (size_t)n) {
        uint64_t nxt = A052257_cur + ((A052257_cur == 2) ? 1 : 2);
        while (!A052257_isprime(nxt)) nxt += 2;
        if (nxt - A052257_cur == 10) {
            if (A052257_cnt == A052257_cap) {
                size_t nc = A052257_cap ? A052257_cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc((void *)A052257_gaps, nc * sizeof(uint64_t));
                if (!t) abort();
                A052257_gaps = t;
                A052257_cap = nc;
            }
            A052257_gaps[A052257_cnt++] = A052257_cur;
        }
        A052257_cur = nxt;
    }
    uint64_t p = A052257_gaps[n - 1];
    uint64_t best = 0;
    for (uint64_t j = p + 1; j < p + 10; ++j) {
        uint64_t l = A052257_lpf(j);
        if (l != j && l > best) best = l;
    }
    return (seq_t)best;
}
