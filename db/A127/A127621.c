/*
 * A127621  Numbers which do not occur in A056127.
 * https://oeis.org/A127621
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A056127 (A056127(k) = min m
 *            with prod_{i<=m} p_i > p_{m+1}^k); computed by a search over the
 *            nondecreasing A056127 values, counting the gaps
 * Range:     u8 n <= 41, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/is_prime.h"

static uint64_t *A127621_primes = NULL;
static double *A127621_cum = NULL;
static size_t A127621_cnt = 0;
static size_t A127621_cap = 0;

static void A127621_ensure(size_t needed)
{
    if (A127621_cnt >= needed) return;
    if (A127621_cap < needed) {
        size_t nc = A127621_cap ? A127621_cap * 2 : 64;
        if (nc < needed) nc = needed;
        uint64_t *tp = (uint64_t *)realloc(A127621_primes, nc * sizeof(uint64_t));
        if (!tp) exit(EXIT_FAILURE);
        A127621_primes = tp;
        double *tc = (double *)realloc(A127621_cum, (nc + 1) * sizeof(double));
        if (!tc) exit(EXIT_FAILURE);
        A127621_cum = tc;
        A127621_cap = nc;
    }
    if (A127621_cnt == 0) A127621_cum[0] = 0.0;
    uint64_t v = (A127621_cnt == 0) ? 2ULL : A127621_primes[A127621_cnt - 1] + 1ULL;
    while (A127621_cnt < needed) {
        if (is_prime((idx_t)v)) {
            A127621_primes[A127621_cnt] = v;
            A127621_cum[A127621_cnt + 1] = A127621_cum[A127621_cnt] + log((double)v);
            A127621_cnt++;
        }
        v++;
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t prev = 1;
    size_t m = 1;
    for (idx_t k = 1; ; ++k) {
        for (;;) {
            A127621_ensure(m + 1);
            double left = A127621_cum[m];
            double right = (double)k * log((double)A127621_primes[m]);
            if (left > right) break;
            m++;
        }
        idx_t v = (idx_t)m;
        idx_t missing = v - prev - 1;
        if (count + missing >= n) return (seq_t)(prev + (n - count));
        count += missing;
        prev = v;
    }
}
