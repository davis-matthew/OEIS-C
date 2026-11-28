/*
 * A115828  Sequence A115827 in binary.
 * https://oeis.org/A115828
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A115827(n)); A115827 = integers i with (5*i) &
 *            (6*i) == 0, found by a memoized search
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 19, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A115827_cache = NULL;
static size_t A115827_len = 0;
static size_t A115827_cap = 0;
static uint64_t A115827_next = 0;

static uint64_t A115827_term(idx_t n)
{
    while (A115827_len <= (size_t)n) {
        uint64_t i = A115827_next++;
        if (((5 * i) & (6 * i)) == 0) {
            if (A115827_len >= A115827_cap) {
                size_t nc = A115827_cap ? A115827_cap * 2 : 256;
                A115827_cache = (uint64_t *)realloc(A115827_cache, nc * sizeof(uint64_t));
                A115827_cap = nc;
            }
            A115827_cache[A115827_len++] = i;
        }
    }
    return A115827_cache[(size_t)n];
}

seq_t a(idx_t n)
{
    uint64_t v = A115827_term(n);
    seq_t result = 0;
    seq_t p = 1;
    while (v > 0) {
        if (v & 1) result += p;
        v >>= 1;
        if (v > 0) p *= 10;
    }
    return result;
}
