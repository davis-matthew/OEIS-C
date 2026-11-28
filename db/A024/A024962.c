/*
 * A024962  a(n) = s(n+3)/3, where s is A024961.
 * https://oeis.org/A024962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/3, where s = A024961: s(k) =
 *            Sum_{i=1..floor((k+2)/4)} s(2i-1)*s(k-2i+1), s(1)=2, s(2)=1,
 *            s(3)=3. Equivalent for t(k)=s(k)/3: t(3)=1, t(k) = 2*t(k-1) +
 *            3*Sum_{i=2..floor((k+2)/4)} t(2i-1)*t(k-2i+1); a(n)=t(n+3)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 22, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t K = n + 3;
    seq_t *t = mem_new(seq_t, (size_t)K + 1);
    if (!t) return 0;
    t[3] = 1;
    for (idx_t k = 4; k <= K; ++k) {
        idx_t limit = (k + 2) / 4;
        seq_t sum = 0;
        for (idx_t i = 2; i <= limit; ++i) {
            sum += t[2 * i - 1] * t[k - 2 * i + 1];
        }
        t[k] = (seq_t)2 * t[k - 1] + (seq_t)3 * sum;
    }
    seq_t r = t[K];
    mem_free(t);
    return r;
}
