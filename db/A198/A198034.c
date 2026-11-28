/*
 * A198034  Positions of records in A066674.
 * https://oeis.org/A198034
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th record in A066674, where A066674(k) =
 *            least prime q == 1 (mod prime(k)); computed by direct search
 * Range:     u8 n <= 22, u16 n <= 73, u32 n <= 110, u64 n <= 110,
 *            u128 n <= 110, big any n
 * Validated: full, pass, 110 terms through n = 110 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *rec_pos = NULL;
static size_t rec_cnt = 0, rec_cap = 0;
static uint64_t st_idx = 0, st_p = 1, st_max = 0;

static uint64_t A198034_least_prime_1mod(uint64_t p)
{
    uint64_t k = 1;
    for (;;) {
        uint64_t m = k * p + 1;
        if (is_prime_u64(m)) return m;
        ++k;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (rec_cnt < (size_t)n) {
        uint64_t p = st_p + 1;
        while (!is_prime_u64(p)) ++p;
        st_p = p;
        st_idx++;
        uint64_t v = A198034_least_prime_1mod(p);
        if (v > st_max) {
            st_max = v;
            if (rec_cnt == rec_cap) {
                rec_cap = rec_cap ? rec_cap * 2 : 256;
                rec_pos = (uint64_t *)realloc(rec_pos, rec_cap * sizeof(uint64_t));
            }
            rec_pos[rec_cnt++] = st_idx;
        }
    }
    return (seq_t)rec_pos[n - 1];
}
