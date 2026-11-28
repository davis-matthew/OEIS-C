/*
 * A226774  Integers a(n) = Sum_{i=1..q} 1/d(i) where d(i) are the divisors of
 *          A225110(n) for some q.
 * https://oeis.org/A226774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum_{i=1..q} 1/d(i), d(i) the divisors of A225110(n) in
 *            increasing order, q the smallest q>1 giving an integer (a(1)=1);
 *            computed by search over m
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static int A226774_cmp(const void *p, const void *q)
{
    uint64_t x = *(const uint64_t*)p;
    uint64_t y = *(const uint64_t*)q;
    return (x > y) - (x < y);
}

static uint64_t A226774_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t r = x % y; x = y; y = r; }
    return x;
}

static uint64_t *A226774_cache = NULL;
static size_t A226774_cap = 0;
static size_t A226774_len = 0;
static uint64_t A226774_last = 1;

seq_t a(idx_t n)
{
    if (A226774_len == 0) {
        A226774_cap = 64;
        A226774_cache = (uint64_t*)malloc(A226774_cap * sizeof(uint64_t));
        A226774_cache[0] = 1;
        A226774_len = 1;
        A226774_last = 1;
    }
    size_t need = (size_t)n;
    while (A226774_len < need) {
        ++A226774_last;
        uint64_t m = A226774_last;
        uint64_t pr[64], ex[64];
        size_t cnt = 0;
        factor_u64(m, pr, ex, &cnt);

        size_t dcap = 16, dlen = 1;
        uint64_t *divs = (uint64_t*)malloc(dcap * sizeof(uint64_t));
        divs[0] = 1;
        for (size_t i = 0; i < cnt; ++i) {
            size_t cur = dlen;
            uint64_t power = 1;
            for (uint64_t k = 1; k <= ex[i]; ++k) {
                power *= pr[i];
                for (size_t j = 0; j < cur; ++j) {
                    if (dlen == dcap) {
                        dcap <<= 1;
                        divs = (uint64_t*)realloc(divs, dcap * sizeof(uint64_t));
                    }
                    divs[dlen++] = divs[j] * power;
                }
            }
        }
        qsort(divs, dlen, sizeof(uint64_t), A226774_cmp);

        /* sum of 1/d = num/den, den divides m */
        uint64_t num = 0, den = 1;
        bool good = false;
        for (size_t i = 0; i < dlen; ++i) {
            uint64_t d = divs[i];
            uint64_t g0 = A226774_gcd(den, d);
            uint64_t l = den / g0 * d;
            uint64_t nn = num * (l / den) + l / d;
            uint64_t g = A226774_gcd(nn, l);
            num = nn / g;
            den = l / g;
            if (i >= 1 && den == 1) { good = true; break; }
        }
        free(divs);
        if (good) {
            if (A226774_len == A226774_cap) {
                A226774_cap <<= 1;
                A226774_cache = (uint64_t*)realloc(A226774_cache, A226774_cap * sizeof(uint64_t));
            }
            A226774_cache[A226774_len++] = num;
        }
    }
    return (seq_t)A226774_cache[need - 1];
}
