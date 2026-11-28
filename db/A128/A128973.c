/*
 * A128973  Triangle formed by reading A038622 mod 2 .
 * https://oeis.org/A128973
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) mod 2 where n = r(r+1)/2 + k and A038622 is
 *            T(0,0)=1, T(r,0)=2*T(r-1,0)+T(r-1,1),
 *            T(r,k)=T(r-1,k-1)+T(r-1,k)+T(r-1,k+1) for k>=1; computed mod 2
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        ++r;
    }
    size_t k = (size_t)(n - start);
    size_t sz = (size_t)r + 3;
    unsigned char *prev = (unsigned char *)calloc(sz, 1);
    unsigned char *cur = (unsigned char *)calloc(sz, 1);
    if (!prev || !cur) { free(prev); free(cur); return 0; }
    prev[0] = 1;
    for (size_t i = 1; i <= (size_t)r; ++i) {
        memset(cur, 0, sz);
        cur[0] = prev[1];
        for (size_t j = 1; j <= i; ++j)
            cur[j] = (unsigned char)(prev[j - 1] ^ prev[j] ^ prev[j + 1]);
        unsigned char *t = prev; prev = cur; cur = t;
    }
    seq_t res = (seq_t)prev[k];
    free(prev);
    free(cur);
    return res;
}
