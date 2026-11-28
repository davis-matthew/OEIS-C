/*
 * A195901  Integers k>1 such that A141822(k)=5.
 * https://oeis.org/A195901
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, bref, more, hard
 * Formula:   search: a(n) = n-th integer k>1 with A141822(k)=5, i.e. no p
 *            coprime to k has all continued-fraction quotients of p/k <= 4,
 *            but some p has all quotients <= 5 (search capped at k < 200000)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 3, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 3 terms through n = 3 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A195901_bounded(idx_t k, idx_t B)
{
    for (idx_t p = 1; p < k; ++p) {
        idx_t x = k, y = p;
        int ok = 1;
        while (y) {
            idx_t q = x / y;
            if (q > B) { ok = 0; break; }
            idx_t r = x % y;
            x = y;
            y = r;
        }
        if (ok && x == 1) return 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t count = 0;
    for (idx_t k = 2; k < 200000; ++k) {
        if (!A195901_bounded(k, 4) && A195901_bounded(k, 5)) {
            if (++count == n) return (seq_t)k;
        }
    }
    return (seq_t)0;
}
