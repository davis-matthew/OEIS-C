/*
 * A077192  {Concatenation of n-1 and n+1}/n where n is a member of A069871.
 * https://oeis.org/A077192
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = m - m/k + 2 where k = n-th member of A069871 (3, 9, 11,
 *            33, 111, 142857, 333, ...) and m = 10^d - 1, d = number of
 *            digits of k+1. This equals concat(k-1,k+1)/k. Members are merged
 *            from the families (10^j-1)/3, (10^j-1)/9 (j>=2), (10^(6j)-1)/7,
 *            plus 9
 * Range:     u8 n <= 2, u16 n <= 8, u32 n <= 19, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    seq_t va = 3, vb = 11, vc = 142857;
    bool nine_used = false;
    seq_t k = 0;
    idx_t i;
    for (i = 1; i <= n; i++) {
        seq_t best = va;
        int which = 0;
        if (vb < best) { best = vb; which = 1; }
        if (vc < best) { best = vc; which = 2; }
        if (!nine_used && (seq_t)9 < best) { best = 9; which = 3; }
        k = best;
        if (which == 0) va = va * 10 + 3;
        else if (which == 1) vb = vb * 10 + 1;
        else if (which == 2) vc = vc * 1000000 + 142857;
        else nine_used = true;
    }
    seq_t m = 1;
    seq_t kp = k + 1;
    while (m <= kp) {
        seq_t nx = m * 10;
        if (nx / 10 != m) break;
        m = nx;
    }
    m = m - 1;
    return m - m / k + 2;
}
