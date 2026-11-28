/*
 * A105996  A050030(2^n+1).
 * https://oeis.org/A105996
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A050030(2^n+1), where A050030(1)=A050030(2)=1 and
 *            A050030(k)=A050030(k-1)+A050030(k-1-2^p) for k>=3, with 2^p <
 *            k-1 <= 2^(p+1)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static unsigned A050030_floor_log2(idx_t v)
{
    unsigned p = 0;
    while (v >>= 1) ++p;
    return p;
}

seq_t a(idx_t n)
{
    idx_t N = ((idx_t)1 << n) + 1;
    seq_t *c = mem_new(seq_t, (size_t)(N + 1));
    seq_t res;
    idx_t i;
    c[1] = (seq_t)1;
    c[2] = (seq_t)1;
    for (i = 3; i <= N; ++i) {
        idx_t im1 = i - 1;
        unsigned p = A050030_floor_log2(im1 - 1);
        idx_t m = im1 - ((idx_t)1 << p);
        c[i] = c[i - 1] + c[m];
    }
    res = c[N];
    mem_free(c);
    return res;
}
