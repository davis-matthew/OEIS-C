/*
 * A046936  Same rule as Aitken triangle (A011971) except a(0,0)=0, a(1,0)=1.
 * https://oeis.org/A046936
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, easy, nice, nonn
 * Formula:   triangle T(r,k), 0<=k<=r, read by rows; T(0,0)=0, T(1,0)=1,
 *            T(r,0)=T(r-1,r-1) for r>=2, T(r,k)=T(r,k-1)+T(r-1,k-1) for k>=1;
 *            a(n)=T(r,k) with n=r(r+1)/2+k
 * Range:     u8 n <= 24, u16 n <= 53, u32 n <= 132, u64 n <= 345,
 *            u128 n <= 946, big any n
 * Validated: full, pass, 8001 terms through n = 8000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n)
        ++r;
    idx_t k = n - (r * (r + 1)) / 2;

    size_t len = (size_t)r + 2;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);

    prev[0] = (seq_t)0; /* row 0 */
    for (size_t i = 1; i <= (size_t)r; ++i) {
        cur[0] = (i == 1) ? (seq_t)1 : prev[i - 1];
        for (size_t j = 1; j <= i; ++j)
            cur[j] = cur[j - 1] + prev[j - 1];
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t result = prev[(size_t)k];
    mem_free(prev);
    mem_free(cur);
    return result;
}
