/*
 * A024732  a(n) = s(n+3)/6, where s is A024731.
 * https://oeis.org/A024732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/6 with s(m) = Sum_{i=1..floor((m+1)/4)}
 *            s(2*i-1)*s(m-2*i+1), s(1)=s(2)=1, s(3)=6 (A024731). Computed via
 *            t(m)=s(m)/6: t(3)=1, t(m)=t(m-1)+6*Sum_{i=2..floor((m+1)/4)}
 *            t(2i-1)*t(m-2i+1) for m>=4; a(n)=t(n+3)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t N = (size_t)n + 3;
    seq_t *t = mem_new(seq_t, N + 1);
    if (!t) exit(EXIT_FAILURE);
    t[3] = 1;
    for (size_t m = 4; m <= N; ++m) {
        seq_t sum = 0;
        size_t lim = (m + 1) / 4;
        for (size_t i = 2; i <= lim; ++i)
            sum += t[2 * i - 1] * t[m - 2 * i + 1];
        t[m] = t[m - 1] + sum * 6;
    }
    seq_t r = t[N];
    mem_free(t);
    return r;
}
