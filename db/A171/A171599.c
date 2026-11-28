/*
 * A171599  Where record values occur in A175047.
 * https://oeis.org/A171599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th record (strict) in A175047, found by
 *            scanning m = 1, 2, 3, ... with A175047(1) = 1, A175047(m) = 2*(1
 *            + 0^((m+2) mod 4))*A175047(floor(m/2)) + m mod 2
 * Range:     u8 n <= 40, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 A171599_u128;

static A171599_u128 A171599_A175047(uint64_t m)
{
    int top = 63;
    while (top > 0 && !((m >> top) & 1)) top--;
    A171599_u128 v = 1;
    for (int i = top - 1; i >= 0; i--) {
        uint64_t p = m >> i;
        A171599_u128 f = ((p & 3) == 2) ? 2 : 1;
        v = 2 * f * v + (p & 1);
    }
    return v;
}

static uint64_t *A171599_pos = 0;
static size_t A171599_cnt = 0, A171599_cap = 0;
static uint64_t A171599_next = 1;
static A171599_u128 A171599_best = 0;

seq_t a(idx_t n)
{
    while (A171599_cnt < (size_t)n) {
        uint64_t m = A171599_next++;
        A171599_u128 v = A171599_A175047(m);
        if (v > A171599_best) {
            A171599_best = v;
            if (A171599_cnt == A171599_cap) {
                A171599_cap = A171599_cap ? A171599_cap * 2 : 1024;
                A171599_pos = (uint64_t *)realloc(A171599_pos, A171599_cap * sizeof(uint64_t));
            }
            A171599_pos[A171599_cnt++] = m;
        }
    }
    return (seq_t)A171599_pos[n - 1];
}
