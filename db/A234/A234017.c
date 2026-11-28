/*
 * A234017  Inverse function for injection A055938.
 * https://oeis.org/A234017
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; a(n) = 0 if n is in A005187 (A005187(k) = 2k -
 *            popcount(k)), else a(n) = n - #{k>=1 : A005187(k) <= n}
 *            (position of n in A055938); found by binary search
 * Range:     u8 n <= 512, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A005187_f(idx_t k)
{
    idx_t r = 0;
    while (k > 0) {
        r += k;
        k >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* largest m in [0, n] with A005187(m) <= n */
    idx_t lo = 0, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (A005187_f(mid) <= n) lo = mid;
        else hi = mid - 1;
    }
    if (A005187_f(lo) == n) return (seq_t)0;
    return (seq_t)(n - lo);
}
