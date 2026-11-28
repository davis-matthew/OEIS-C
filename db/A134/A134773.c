/*
 * A134773  Primitive elements of A180054.
 * https://oeis.org/A134773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd m such that popcount(3*m) < popcount(m); search
 *            (odd terms of A180054)
 * Range:     u8 n <= 8, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <assert.h>
#include "../utils/mem.h"

static int A134773_pc(seq_t x)
{
    int c = 0;
    while (x != 0) {
        c += (int)(x & 1);
        x >>= 1;
    }
    return c;
}

static seq_t *A134773_arr = NULL;
static size_t A134773_len = 0;
static size_t A134773_cap = 0;
static seq_t A134773_cur = 1;

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A134773_len < (size_t)n) {
        seq_t m = A134773_cur;
        seq_t t = m + m + m;
        if (A134773_pc(t) < A134773_pc(m)) {
            if (A134773_len == A134773_cap) {
                size_t nc = (A134773_cap == 0) ? 16 : A134773_cap * 2;
                seq_t *tmp = mem_resize(seq_t, A134773_arr, nc);
                assert(tmp != NULL);
                A134773_arr = tmp;
                A134773_cap = nc;
            }
            A134773_arr[A134773_len++] = m;
        }
        A134773_cur += 2;
    }
    return A134773_arr[(size_t)n - 1];
}
