/*
 * A196276  Numbers m such that A196274(m) = 1.
 * https://oeis.org/A196276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th odd nonprime (A014076) whose
 *            successor in A014076 is 2 greater, i.e. A196274(m)=1; found by
 *            sieve-like search
 * Range:     u8 n <= 149, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t *A196276_res = NULL;
static size_t A196276_cnt = 0;
static size_t A196276_cap = 0;
static uint64_t A196276_last = 1;   /* current odd nonprime */
static uint64_t A196276_idx = 1;    /* its index in A014076 */

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    while (A196276_cnt < (size_t)n) {
        uint64_t nx = A196276_last + 2;
        while (is_prime((idx_t)nx))
            nx += 2;
        if (nx - A196276_last == 2) {
            if (A196276_cnt == A196276_cap) {
                size_t nc = A196276_cap ? A196276_cap * 2 : 256;
                uint64_t *t = (uint64_t *)realloc(A196276_res, nc * sizeof(uint64_t));
                if (!t)
                    abort();
                A196276_res = t;
                A196276_cap = nc;
            }
            A196276_res[A196276_cnt++] = A196276_idx;
        }
        A196276_last = nx;
        A196276_idx++;
    }
    return (seq_t)A196276_res[(size_t)(n - 1)];
}
