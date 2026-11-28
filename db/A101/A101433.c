/*
 * A101433  Partial sums of A101402.
 * https://oeis.org/A101433
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=0..n} A101402(k); A101402(0)=0, A101402(1)=1,
 *            A101402(m) = A101402(K/2) + A101402(m-1-K/2) for m>=2, K =
 *            smallest power of 2 >= m
 * Range:     u8 n <= 36, u16 n <= 606, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A101433_v = NULL;   /* A101402 values */
static seq_t *A101433_s = NULL;   /* partial sums */
static idx_t A101433_cnt = 0;     /* number of computed entries */

seq_t a(idx_t n)
{
    if (n >= A101433_cnt)
    {
        idx_t newsize = n + 1;
        if (A101433_v == NULL)
        {
            A101433_v = mem_new(seq_t, newsize);
            A101433_s = mem_new(seq_t, newsize);
        }
        else
        {
            A101433_v = mem_resize(seq_t, A101433_v, newsize);
            A101433_s = mem_resize(seq_t, A101433_s, newsize);
        }
        if (!A101433_v || !A101433_s) abort();
        for (idx_t i = A101433_cnt; i <= n; ++i)
        {
            if (i == 0) {
                A101433_v[0] = (seq_t)0;
                A101433_s[0] = (seq_t)0;
            } else if (i == 1) {
                A101433_v[1] = (seq_t)1;
                A101433_s[1] = A101433_s[0] + A101433_v[1];
            } else {
                idx_t k = 1;
                while (k < i) k <<= 1;
                idx_t half = k >> 1;
                A101433_v[i] = A101433_v[half] + A101433_v[i - 1 - half];
                A101433_s[i] = A101433_s[i - 1] + A101433_v[i];
            }
        }
        A101433_cnt = newsize;
    }
    return A101433_s[n];
}
