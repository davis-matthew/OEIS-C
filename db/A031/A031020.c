/*
 * A031020  Position of n-th 1 in A031018.
 * https://oeis.org/A031020
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of
 *            base-7 representations of 1,3,5,7,... (A031018); computed by
 *            incremental scan with memoized positions
 * Range:     u8 n <= 53, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A031020_pos = NULL;
static size_t A031020_cnt = 0, A031020_cap = 0;
static idx_t A031020_odd = 1;     /* next odd number to process */
static idx_t A031020_len = 0;     /* digits written so far */

static void A031020_push(idx_t p)
{
    if (A031020_cnt == A031020_cap) {
        size_t nc = A031020_cap ? A031020_cap * 2 : 64;
        A031020_pos = (idx_t *)realloc(A031020_pos, nc * sizeof(idx_t));
        A031020_cap = nc;
    }
    A031020_pos[A031020_cnt++] = p;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A031020_cnt < (size_t)n) {
        unsigned char d[64];
        int k = 0;
        idx_t x = A031020_odd;
        while (x > 0) {
            d[k++] = (unsigned char)(x % 7);
            x /= 7;
        }
        for (int i = k - 1; i >= 0; --i) {
            ++A031020_len;
            if (d[i] == 1) A031020_push(A031020_len);
        }
        A031020_odd += 2;
    }
    return (seq_t)A031020_pos[n - 1];
}
