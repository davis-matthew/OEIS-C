/*
 * A245542  Partial sums of A160239.
 * https://oeis.org/A245542
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = Sum_{k=0..n} A160239(k); A160239(0)=1,
 *            A160239(2t)=A160239(t), A160239(4t+1)=8*A160239(t),
 *            A160239(4t+3)=2*A160239(2t+1)+8*A160239(t)
 * Range:     u8 n <= 7, u16 n <= 86, u32 n <= 7642, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *f = mem_new(seq_t, len);
    if (!f) abort();
    seq_t sum = 1;
    f[0] = 1;
    for (size_t i = 1; i < len; ++i) {
        seq_t v;
        if ((i & 1) == 0)
            v = f[i >> 1];
        else if ((i & 3) == 1)
            v = 8 * f[(i - 1) >> 2];
        else
            v = 2 * f[(i - 1) >> 1] + 8 * f[(i - 3) >> 2];
        f[i] = v;
        sum += v;
    }
    mem_free(f);
    return sum;
}
