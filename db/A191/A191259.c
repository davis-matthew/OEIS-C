/*
 * A191259  Positions of 1 in A191258.
 * https://oeis.org/A191259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A191258, the fixed point of
 *            0->01, 1->02, 2->03, 3->001 (found by scanning A191258)
 * Range:     u8 n <= 72, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static seq_t A191258_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t len[64][4];
    int depth = 0;
    len[0][0] = len[0][1] = len[0][2] = len[0][3] = 1;

    while (len[depth][0] < n) {
        depth++;
        len[depth][0] = len[depth - 1][0] + len[depth - 1][1];
        len[depth][1] = len[depth - 1][0] + len[depth - 1][2];
        len[depth][2] = len[depth - 1][0] + len[depth - 1][3];
        len[depth][3] = len[depth - 1][0] + len[depth - 1][0]
                        + len[depth - 1][1];
    }

    int symbol = 0;
    idx_t pos = n - 1;

    for (int d = depth; d > 0; --d) {
        const idx_t *prev = len[d - 1];
        idx_t l0 = prev[0];
        switch (symbol) {
            case 0:
                if (pos < l0) symbol = 0;
                else { pos -= l0; symbol = 1; }
                break;
            case 1:
                if (pos < l0) symbol = 0;
                else { pos -= l0; symbol = 2; }
                break;
            case 2:
                if (pos < l0) symbol = 0;
                else { pos -= l0; symbol = 3; }
                break;
            case 3:
                if (pos < l0) {
                    symbol = 0;
                } else if (pos < l0 + l0) {
                    pos -= l0;
                    symbol = 0;
                } else {
                    pos -= l0 + l0;
                    symbol = 1;
                }
                break;
        }
    }
    return (seq_t)symbol;
}

static idx_t *A191259_cache = NULL;
static idx_t A191259_cnt = 0;
static idx_t A191259_cap = 0;
static idx_t A191259_next = 1;

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;

    while (A191259_cnt < n) {
        if (A191258_a(A191259_next) == (seq_t)1) {
            if (A191259_cnt == A191259_cap) {
                idx_t nc = A191259_cap ? A191259_cap * 2 : 64;
                A191259_cache = (idx_t *)realloc(A191259_cache, (size_t)nc * sizeof(idx_t));
                A191259_cap = nc;
            }
            A191259_cache[A191259_cnt++] = A191259_next;
        }
        A191259_next++;
    }
    return (seq_t)A191259_cache[n - 1];
}
