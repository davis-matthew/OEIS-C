/*
 * A214786  Union of A214784 and A214785.
 * https://oeis.org/A214786
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A214783(k) in {k-4, k+6}, where A214783(k) is
 *            the least m with k | Fibonacci(m-1)+3; found by incremental
 *            search
 * Range:     u8 n <= 20, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A214786_ok(uint64_t k)
{
    uint64_t fp = 0, fc = 1 % k, nx, m;
    for (m = 1; m <= k + 6; ++m) {
        if ((fp + 3) % k == 0)
            return (k > 4 && m == k - 4) || m == k + 6;
        nx = (fp + fc) % k;
        fp = fc;
        fc = nx;
    }
    return false;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;
    if (n == 0)
        return 0;
    while (cnt < (size_t)n) {
        uint64_t k = next_k++;
        if (A214786_ok(k)) {
            if (cnt == cap) {
                size_t ncap = cap ? cap * 2 : 128;
                uint64_t *p = (uint64_t *)realloc(terms, ncap * sizeof(uint64_t));
                if (!p)
                    return 0;
                terms = p;
                cap = ncap;
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
