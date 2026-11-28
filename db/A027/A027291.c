/*
 * A027291  a(n) = Sum_{k=0..floor(n/2)+1} (k+1) * A026009(n, k).
 * https://oeis.org/A027291
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)+1} (k+1)*T(n,k), where T is A026009
 *            with T(n,0)=1, T(n,k)=T(n-1,k-1)+T(n-1,k) (T(n-1,k)=0 outside
 *            its row), T(0,0)=1
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t sz = (size_t)(n / 2) + 3;
    seq_t *t = mem_new(seq_t, sz);
    if (!t)
        return 0;
    t[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        size_t top = (size_t)(i / 2) + 1;
        for (size_t k = top; k >= 1; --k)
            t[k] = t[k] + t[k - 1];
    }
    seq_t sum = 0;
    size_t top = (size_t)(n / 2) + 1;
    for (size_t k = 0; k <= top; ++k)
        sum += (seq_t)(k + 1) * t[k];
    mem_free(t);
    return sum;
}
