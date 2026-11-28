/*
 * A031019  Position of n-th 0 in A031018.
 * https://oeis.org/A031019
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A031018, the concatenation of
 *            the base-7 representations of 1, 3, 5, 7, ...; computed by
 *            scanning the digit string and memoizing zero positions
 * Range:     u8 n <= 24, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A031019_zp = NULL;
static size_t A031019_cnt = 0, A031019_cap = 0;
static idx_t A031019_odd = 1, A031019_pos = 0;

static void A031019_push(idx_t p)
{
    if (A031019_cnt == A031019_cap) {
        size_t nc = A031019_cap ? A031019_cap * 2 : 64;
        A031019_zp = (idx_t *)realloc(A031019_zp, nc * sizeof(idx_t));
        A031019_cap = nc;
    }
    A031019_zp[A031019_cnt++] = p;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A031019_cnt < (size_t)n) {
        int d[48];
        int len = 0;
        idx_t x = A031019_odd;
        while (x > 0) {
            d[len++] = (int)(x % 7);
            x /= 7;
        }
        for (int i = len - 1; i >= 0; --i) {
            ++A031019_pos;
            if (d[i] == 0) A031019_push(A031019_pos);
        }
        A031019_odd += 2;
    }
    return (seq_t)A031019_zp[n - 1];
}
