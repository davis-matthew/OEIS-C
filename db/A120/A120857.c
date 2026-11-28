/*
 * A120857  Positions of records in A034694.
 * https://oeis.org/A120857
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th record (strict left-to-right
 *            maximum) in A034694(m) = smallest prime == 1 (mod m); computed
 *            by incremental search
 * Range:     u8 n <= 17, u16 n <= 65, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: full, pass, 89 terms through n = 89 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t A120857_spf1(uint64_t m)
{
    uint64_t k = 1;
    while (1) {
        uint64_t p = m * k + 1;
        if (is_prime_u64(p)) return p;
        ++k;
    }
}

static uint64_t *A120857_rec = NULL;
static size_t A120857_cnt = 0, A120857_cap = 0;
static uint64_t A120857_m = 0;
static uint64_t A120857_max = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A120857_cnt < (size_t)n) {
        ++A120857_m;
        uint64_t v = A120857_spf1(A120857_m);
        if (v > A120857_max) {
            A120857_max = v;
            if (A120857_cnt == A120857_cap) {
                size_t nc = A120857_cap ? A120857_cap * 2 : 128;
                uint64_t *t = (uint64_t *)realloc(A120857_rec, nc * sizeof(uint64_t));
                if (!t) exit(EXIT_FAILURE);
                A120857_rec = t;
                A120857_cap = nc;
            }
            A120857_rec[A120857_cnt++] = A120857_m;
        }
    }
    return (seq_t)A120857_rec[(size_t)n - 1];
}
