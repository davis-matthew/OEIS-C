/*
 * A027282  a(n) = self-convolution of row n of array T given by A026584.
 * https://oeis.org/A027282
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} T(n,k)*T(n,2*n-k), where T = A026584:
 *            T(i,0)=T(i,2i)=1; T(i,1)=T(i,2i-1)=floor(i/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) if i+j odd, else
 *            T(i-1,j-2)+T(i-1,j)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t size = 2 * n + 3;
    seq_t *prev = mem_new(seq_t, size);
    seq_t *cur = mem_new(seq_t, size);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t len = 2 * i + 1;
        for (idx_t k = 0; k < len; ++k) cur[k] = (seq_t)0;
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        cur[1] = (seq_t)(i / 2);
        cur[2 * i - 1] = (seq_t)(i / 2);
        for (idx_t j = 2; i >= 2 && j + 2 <= 2 * i; ++j) {
            if (((i + j) & 1U) == 0U)
                cur[j] = prev[j - 2] + prev[j];
            else
                cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = (seq_t)0;
    for (idx_t k = 0; k <= 2 * n; ++k)
        res += prev[k] * prev[2 * n - k];
    mem_free(prev);
    mem_free(cur);
    return res;
}
