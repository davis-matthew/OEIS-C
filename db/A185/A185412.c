/*
 * A185412  Triangle T(n,m) read by rows: the matrix product A130595 *
 *          A156919.
 * https://oeis.org/A185412
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,m) = Sum_{k=m..n} (-1)^(n-k)*C(n,k)*B(k,m), where B is
 *            A156919: B(k,0)=2^k, B(k,k)=1,
 *            B(k,j)=(2j+2)*B(k-1,j)+(2k-2j+1)*B(k-1,j-1); a(n)=T(r,m) read by
 *            rows
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t m = n - r * (r + 1) / 2;

    size_t len = (size_t)r + 1;
    seq_t *col  = mem_new(seq_t, len);
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur  = mem_new(seq_t, len);
    seq_t *bin  = mem_new(seq_t, len);

    for (size_t k = 0; k < len; ++k) {
        if (k == 0) {
            cur[0] = 1;
        } else {
            cur[0] = prev[0] * 2;
            cur[k] = 1;
            for (size_t j = 1; j < k; ++j) {
                cur[j] = (seq_t)(2 * j + 2) * prev[j]
                       + (seq_t)(2 * k - 2 * j + 1) * prev[j - 1];
            }
        }
        col[k] = ((idx_t)k >= m) ? cur[(size_t)m] : (seq_t)0;
        for (size_t j = 0; j <= k; ++j) prev[j] = cur[j];
    }

    /* binomial row r by addition */
    bin[0] = 1;
    for (size_t i = 1; i < len; ++i) {
        bin[i] = 0;
        for (size_t j = i; j >= 1; --j) bin[j] = bin[j] + bin[j - 1];
    }

    seq_t pos = 0, neg = 0;
    for (size_t k = (size_t)m; k < len; ++k) {
        seq_t term = bin[k] * col[k];
        if (((r - (idx_t)k) & 1) != 0) neg = neg + term;
        else pos = pos + term;
    }
    seq_t res = pos - neg;

    mem_free(col);
    mem_free(prev);
    mem_free(cur);
    mem_free(bin);
    return res;
}
