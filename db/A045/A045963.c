/*
 * A045963  Numbers k in A045954 such that 2*k-1 is prime.
 * https://oeis.org/A045963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve: build the Even-Lucky numbers (A045954) by the lucky-type
 *            sieve on the even numbers, then keep those k with 2*k-1 prime
 * Range:     u8 n <= 21, u16 n <= 1194, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A045963_cache = NULL;
static size_t A045963_cnt = 0;

static void A045963_build(size_t m)
{
    uint64_t *list = (uint64_t *)malloc(m * sizeof(uint64_t));
    size_t len = m, i, r, w;
    for (i = 0; i < m; ++i) list[i] = 2 * (uint64_t)(i + 1);
    i = 1;
    while (i < len) {
        size_t step = (size_t)list[i];
        if (step > len) break;
        w = step - 1;
        for (r = step; r < len; ++r) {
            if ((r + 1) % step != 0) list[w++] = list[r];
        }
        len = w;
        ++i;
    }
    uint64_t *res = (uint64_t *)malloc((len + 1) * sizeof(uint64_t));
    size_t c = 0;
    for (r = 0; r < len; ++r) {
        if (is_prime_u64(2 * list[r] - 1)) res[c++] = list[r];
    }
    free(list);
    free(A045963_cache);
    A045963_cache = res;
    A045963_cnt = c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((size_t)n > A045963_cnt) {
        size_t m = (size_t)n * 40;
        if (m < 2000) m = 2000;
        for (;;) {
            A045963_build(m);
            if (A045963_cnt >= (size_t)n) break;
            m *= 2;
        }
    }
    return (seq_t)A045963_cache[n - 1];
}
