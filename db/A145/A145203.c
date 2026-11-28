/*
 * A145203  a(n) = pi(A002407(n)).
 * https://oeis.org/A145203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pi(A002407(n)), where A002407 lists the primes 3k(k+1)+1
 *            (k>=1); found by search with a Miller-Rabin test, then pi is
 *            computed with a Lucy_Hedgehog prime-counting sieve
 * Range:     u8 n <= 11, u16 n <= 154, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64, mulmod, powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mulmod.h"
#include "../utils/powmod_u64.h"

static uint64_t *A145203_vals = NULL;
static uint64_t A145203_cnt = 0;
static uint64_t A145203_cap = 0;
static uint64_t A145203_lastk = 0;

static uint64_t A145203_cuban(uint64_t n) {
    while (A145203_cnt < n) {
        uint64_t k = ++A145203_lastk;
        uint64_t v = 3 * k * (k + 1) + 1;
        if (is_prime_u64(v)) {
            if (A145203_cnt == A145203_cap) {
                uint64_t nc = A145203_cap ? A145203_cap * 2 : 1024;
                A145203_vals = (uint64_t *)realloc(A145203_vals, (size_t)nc * sizeof(uint64_t));
                A145203_cap = nc;
            }
            A145203_vals[A145203_cnt++] = v;
        }
    }
    return A145203_vals[n - 1];
}

static uint64_t A145203_isqrt(uint64_t x) {
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static uint64_t A145203_pi(uint64_t x) {
    if (x < 2) return 0;
    uint64_t r = A145203_isqrt(x);
    uint64_t *lo = (uint64_t *)malloc((size_t)(r + 2) * sizeof(uint64_t));
    uint64_t *hi = (uint64_t *)malloc((size_t)(r + 2) * sizeof(uint64_t));
    uint64_t i, p;
    for (i = 1; i <= r; i++) {
        lo[i] = i - 1;
        hi[i] = x / i - 1;
    }
    for (p = 2; p <= r; p++) {
        if (lo[p] == lo[p - 1]) continue;
        uint64_t pc = lo[p - 1];
        uint64_t p2 = p * p;
        uint64_t lim = x / p2;
        if (lim > r) lim = r;
        for (i = 1; i <= lim; i++) {
            uint64_t d = i * p;
            uint64_t t = (d <= r) ? hi[d] : lo[x / d];
            hi[i] -= t - pc;
        }
        for (i = r; i >= p2; i--) {
            lo[i] -= lo[i / p] - pc;
        }
    }
    uint64_t res = hi[1];
    free(lo);
    free(hi);
    return res;
}

seq_t a(idx_t n) {
    uint64_t v = A145203_cuban((uint64_t)n);
    return (seq_t)A145203_pi(v);
}
