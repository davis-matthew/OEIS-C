/*
 * A143540  Triangle read by rows, (A143538)^2; 1<=k<=n.
 * https://oeis.org/A143540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T2(r,k) where n is flattened row r, column k (1<=k<=r),
 *            and T2(r,k) = [k prime] * (pi(r) - pi(k-1)), the square of the
 *            lower-triangular 0/1 prime-column matrix A143538
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* minimal r with r(r+1)/2 >= n, binary search (r < 2^33 for 64-bit n) */
    idx_t lo = 0, hi = (idx_t)1 << 33;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri < n) lo = mid + 1;
        else hi = mid;
    }
    idx_t r = lo;
    idx_t prev = (r - 1) * r / 2;
    idx_t k = n - prev;
    if (!is_prime(k)) return (seq_t)0;
    seq_t cnt = 0;
    for (idx_t j = k; j <= r; ++j) {
        if (is_prime(j)) ++cnt;
    }
    return cnt;
}
