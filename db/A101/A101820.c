/*
 * A101820  Triangle read by rows: T(n,h)/(n-1), where T is the array in
 *          A101819.
 * https://oeis.org/A101820
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,h)/(r-1) with T(r,h) = C(r-1,h)*h!*S2(r,h), read by
 *            rows (r>=2, 1<=h<=r-1), i.e. a = S2(r,h) * (r-2)(r-3)...(r-h),
 *            where S2 is the Stirling number of the second kind
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A101820_stirling2(idx_t n, idx_t k)
{
    seq_t *s = mem_new(seq_t, (size_t)(k + 1));
    s[0] = 1; /* S(0,0) = 1 */
    for (idx_t i = 1; i <= n; ++i) {
        idx_t top = (i < k) ? i : k;
        for (idx_t j = top; j >= 1; --j) {
            s[j] = (seq_t)j * s[j] + s[j - 1];
        }
        s[0] = 0;
    }
    seq_t r = s[k];
    mem_free(s);
    return r;
}

seq_t a(idx_t n)
{
    idx_t r = 2;
    idx_t p = n;
    while (p >= r - 1) {
        p -= (r - 1);
        ++r;
    }
    idx_t h = p + 1;

    seq_t ff = 1;
    for (idx_t i = 1; i < h; ++i) {
        ff *= (seq_t)(r - 1 - i);
    }
    return A101820_stirling2(r, h) * ff;
}
