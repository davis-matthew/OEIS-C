/*
 * A031023  Position of n-th 4 in A031018.
 * https://oeis.org/A031023
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of the
 *            base-7 representations of 1, 3, 5, 7, ... (A031018); found by
 *            scanning the odd numbers and memoizing the positions
 * Range:     u8 n <= 27, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A031023_pos = NULL;
static size_t A031023_cnt = 0;
static size_t A031023_cap = 0;
static uint64_t A031023_next_odd = 1;
static uint64_t A031023_cur = 0;

static void A031023_push(uint64_t p)
{
    if (A031023_cnt == A031023_cap) {
        size_t nc = A031023_cap ? A031023_cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(A031023_pos, nc * sizeof(uint64_t));
        if (!t) abort();
        A031023_pos = t;
        A031023_cap = nc;
    }
    A031023_pos[A031023_cnt++] = p;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A031023_cnt < (size_t)n) {
        uint64_t m = A031023_next_odd;
        int d[40];
        int len = 0;
        uint64_t x = m;
        do {
            d[len++] = (int)(x % 7);
            x /= 7;
        } while (x > 0);
        for (int i = len - 1; i >= 0; --i) {
            A031023_cur++;
            if (d[i] == 4) A031023_push(A031023_cur);
        }
        A031023_next_odd += 2;
    }
    return (seq_t)A031023_pos[(size_t)(n - 1)];
}
