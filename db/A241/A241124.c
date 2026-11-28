/*
 * A241124  Smallest k such that the factorization of k! over distinct terms
 *          of A050376 contains at least n nonprime terms of A050376.
 * https://oeis.org/A241124
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that sum_{primes p<=k}
 *            popcount(floor(v_p(k!)/2)) >= n (unique representation of k! as
 *            a product of distinct p^(2^j); nonprime terms are those with
 *            j>=1). Computed by incrementally building k! exponents and
 *            scanning k
 * Range:     u8 n <= 54, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *ex_arr = NULL;
static size_t ex_cap = 0;
static uint64_t cur_k = 1;
static long long cur_cnt = 0;
static uint64_t *firstk = NULL;
static size_t found = 0, first_cap = 0;

static int pc32(uint32_t x) {
    int c = 0;
    while (x) { x &= x - 1; c++; }
    return c;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (found < (size_t)n) {
        cur_k++;
        uint64_t k = cur_k;
        if (k + 1 > ex_cap) {
            size_t nc = ex_cap ? ex_cap * 2 : 1024;
            while (nc < k + 1) nc *= 2;
            ex_arr = (uint32_t *)realloc(ex_arr, nc * sizeof(uint32_t));
            for (size_t i = ex_cap; i < nc; i++) ex_arr[i] = 0;
            ex_cap = nc;
        }
        uint64_t m = k;
        for (uint64_t d = 2; d * d <= m; d++) {
            if (m % d == 0) {
                uint32_t c = 0;
                while (m % d == 0) { m /= d; c++; }
                uint32_t e = ex_arr[d], e2 = e + c;
                cur_cnt += pc32(e2 >> 1) - pc32(e >> 1);
                ex_arr[d] = e2;
            }
        }
        if (m > 1) {
            uint32_t e = ex_arr[m], e2 = e + 1;
            cur_cnt += pc32(e2 >> 1) - pc32(e >> 1);
            ex_arr[m] = e2;
        }
        while ((long long)found < cur_cnt) {
            if (found + 1 > first_cap) {
                first_cap = first_cap ? first_cap * 2 : 256;
                firstk = (uint64_t *)realloc(firstk, first_cap * sizeof(uint64_t));
            }
            firstk[found++] = k;
        }
    }
    return (seq_t)firstk[(size_t)n - 1];
}
