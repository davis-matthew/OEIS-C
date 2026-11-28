/*
 * A031024  Position of n-th 5 in A031018.
 * https://oeis.org/A031024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the concatenation of
 *            base-7 representations of 1,3,5,7,... (A031018); computed by
 *            scanning the odd numbers and recording positions of 5s
 * Range:     u8 n <= 28, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A031024_pos = NULL;
static size_t A031024_cnt = 0;
static size_t A031024_cap = 0;
static idx_t A031024_next_odd = 1;
static idx_t A031024_cur_pos = 0;

static void A031024_extend(void)
{
    idx_t m = A031024_next_odd;
    int digs[40];
    int len = 0;
    idx_t t = m;
    do {
        digs[len++] = (int)(t % 7);
        t /= 7;
    } while (t > 0);
    for (int i = len - 1; i >= 0; --i) {
        A031024_cur_pos++;
        if (digs[i] == 5) {
            if (A031024_cnt == A031024_cap) {
                size_t nc = A031024_cap ? A031024_cap * 2 : 64;
                A031024_pos = (idx_t *)realloc(A031024_pos, nc * sizeof(idx_t));
                A031024_cap = nc;
            }
            A031024_pos[A031024_cnt++] = A031024_cur_pos;
        }
    }
    A031024_next_odd += 2;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A031024_cnt < (size_t)n)
        A031024_extend();
    return (seq_t)A031024_pos[n - 1];
}
