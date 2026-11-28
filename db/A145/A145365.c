/*
 * A145365  Row sums of triangle A145364 (S1hat(-2)) and partition array
 *          A145363 (M31hat(-2)).
 * https://oeis.org/A145365
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = Sum_{c=1..n} T(n,c), where with s=n-c, L=max(s-c,0),
 *            U=floor(s/2): T(n,c) = (L<=U) ? 2^(s-L+1) - 2^(s-U) : 0 (this is
 *            A145364(n,c))
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t cnt = n + 2;
    seq_t *p = mem_new(seq_t, cnt);
    p[0] = 1;
    for (idx_t i = 1; i < cnt; i++) p[i] = p[i - 1] * 2;
    seq_t sum = 0;
    for (idx_t c = 1; c <= n; c++) {
        idx_t s = n - c;
        idx_t L = (s > c) ? (s - c) : 0;
        idx_t U = s / 2;
        if (L > U) continue;
        sum += p[(s - L) + 1] - p[s - U];
    }
    mem_free(p);
    return sum;
}
