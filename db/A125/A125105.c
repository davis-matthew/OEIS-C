/*
 * A125105  Triangular array with the first half of the odd-indexed rows of
 *          A048004.
 * https://oeis.org/A125105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = A048004(2*n-1,k), 0 <= k < n. * A048004(m,k) = F(m,k) -
 *            F(m,k-1), where F(m,k) = number of binary strings * of length m
 *            with no run of k+1 consecutive 1's: * F(i,k) = 2^i for i <= k,
 *            F(k+1,k) = 2^(k+1) - 1, * F(i,k) = 2*F(i-1,k) - F(i-k-2,k) for i
 *            >= k+2. * a(n) is read by rows: row r (r...
 * Range:     u8 n <= 17, u16 n <= 47, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A125105_F(idx_t m, idx_t k, seq_t *buf)
{
    for (idx_t i = 0; i <= m; ++i) {
        if (i == 0) {
            buf[i] = (seq_t)1;
        } else if (i <= k) {
            buf[i] = buf[i - 1] * 2;
        } else if (i == k + 1) {
            buf[i] = buf[i - 1] * 2 - 1;
        } else {
            buf[i] = buf[i - 1] * 2 - buf[i - k - 2];
        }
    }
    return buf[m];
}

seq_t a(idx_t n)
{
    /* smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = (idx_t)4294967296ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - 1 - r * (r - 1) / 2;
    idx_t m = 2 * r - 1;

    seq_t *buf = mem_new(seq_t, (size_t)(m + 1));
    seq_t res = A125105_F(m, k, buf);
    if (k > 0)
        res = res - A125105_F(m, k - 1, buf);
    mem_free(buf);
    return res;
}
