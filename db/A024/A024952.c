/*
 * A024952  a(n) = s(n+3)/5, where s is A024951.
 * https://oeis.org/A024952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/5, where s(m) = Sum_{i=1..floor((m+2)/4)}
 *            s(2i-1)*s(m-2i+1), s(1)=s(2)=1, s(3)=5
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 26, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A024952_small(idx_t j)
{
    return (j == 3) ? 5 : 1;
}

seq_t a(idx_t n)
{
    idx_t N = n + 3;
    seq_t *b = mem_new(seq_t, (size_t)N + 1);
    if (!b) abort();
    /* b[j] = s(j)/5 for j >= 4 */
    for (idx_t m = 4; m <= N; ++m) {
        idx_t k = (m + 2) / 4;
        seq_t rest = 0;
        seq_t ss = 0;
        for (idx_t i = 1; i <= k; ++i) {
            idx_t x = 2 * i - 1;
            idx_t y = m - 2 * i + 1;
            if (x <= 3 && y <= 3) {
                ss += A024952_small(x) * A024952_small(y);
            } else if (x <= 3) {
                rest += A024952_small(x) * b[y];
            } else if (y <= 3) {
                rest += b[x] * A024952_small(y);
            } else {
                rest += 5 * b[x] * b[y];
            }
        }
        b[m] = rest + ss / 5;
    }
    seq_t res = b[N];
    mem_free(b);
    return res;
}
