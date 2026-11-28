/*
 * A175281  Numbers k such that 6k+1 is a term in A005471.
 * https://oeis.org/A175281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (p-1)/6 where p is the n-th prime of the form m^2+m+7
 *            (m>=0), i.e. the n-th term of A005471; found by a search over m
 * Range:     u8 n <= 17, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A175281_vals = NULL;
static idx_t A175281_cnt = 0;
static idx_t A175281_cap = 0;
static uint64_t A175281_next_m = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (A175281_cnt < n) {
        uint64_t m = A175281_next_m++;
        uint64_t v = m * m + m + 7;
        if (is_prime_u64(v)) {
            if (A175281_cnt == A175281_cap) {
                idx_t ncap = A175281_cap ? A175281_cap * 2 : 1024;
                uint64_t *p = (uint64_t *)realloc(A175281_vals, (size_t)ncap * sizeof(uint64_t));
                if (!p) return 0;
                A175281_vals = p;
                A175281_cap = ncap;
            }
            A175281_vals[A175281_cnt++] = v;
        }
    }
    return (seq_t)((A175281_vals[n - 1] - 1) / 6);
}
