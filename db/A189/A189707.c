/*
 * A189707  Positions of 0 in A189706; complement of A189708.
 * https://oeis.org/A189707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A189706(m)=0, where A189706(3k-2)=0,
 *            A189706(3k-1)=1-A189706(k), A189706(3k)=1 (found by scanning m
 *            upward)
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A189706_val(idx_t m)
{
    int flip = 0;
    for (;;) {
        idx_t r = m % 3;
        if (r == 1) return 0 ^ flip;
        if (r == 0) return 1 ^ flip;
        m = (m + 1) / 3;
        flip ^= 1;
    }
}

static idx_t *A189707_pos = NULL;
static size_t A189707_cnt = 0, A189707_cap = 0;
static idx_t A189707_next = 1;

seq_t a(idx_t n)
{
    while (A189707_cnt < (size_t)n) {
        if (A189706_val(A189707_next) == 0) {
            if (A189707_cnt == A189707_cap) {
                size_t nc = A189707_cap ? A189707_cap * 2 : 1024;
                idx_t *p = (idx_t *)realloc(A189707_pos, nc * sizeof(idx_t));
                if (!p) abort();
                A189707_pos = p;
                A189707_cap = nc;
            }
            A189707_pos[A189707_cnt++] = A189707_next;
        }
        A189707_next++;
    }
    return (seq_t)A189707_pos[(size_t)n - 1];
}
