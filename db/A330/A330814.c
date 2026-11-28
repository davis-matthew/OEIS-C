/*
 * A330814  a(1) = 1; a(n+1) = Sum_{k=1..n} {q(a(k)): q(a(k)) = q(a(n))},
 *          where q(n) = A007953(n) + A055642(n).
 * https://oeis.org/A330814
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; a(n+1) = k(n)*q(a(n)), where k(n) = number of j<=n
 *            with q(a(j)) = q(a(n)), q(m) = A007953(m) + A055642(m); computed
 *            by direct simulation
 * Range:     u8 n <= 158, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned A330814_q(seq_t v)
{
    unsigned sum = 0, digits = 0;
    if (v == 0) return 1;
    while (v > 0) {
        sum += (unsigned)(v % 10);
        digits++;
        v /= 10;
    }
    return sum + digits;
}

seq_t a(idx_t n)
{
    static unsigned cnt[8192];
    unsigned i;
    for (i = 0; i < 8192; i++) cnt[i] = 0;

    seq_t cur = 1;
    idx_t idx;
    for (idx = 1; idx < n; idx++) {
        unsigned q = A330814_q(cur);
        cnt[q]++;
        cur = (seq_t)cnt[q] * (seq_t)q;
    }
    return cur;
}
