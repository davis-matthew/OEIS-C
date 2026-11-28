/*
 * A101438  Inverse permutation to A101369.
 * https://oeis.org/A101438
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   inverse permutation of A101369, where A101369(2k-1) = 1 +
 *            floor((2k-1)/sqrt(2)) and A101369(2k) = 2k +
 *            floor((2k-1)/sqrt(2)); a(n) = the index i with A101369(i) = n,
 *            found by binary search over the odd-index and even-index
 *            branches
 * Range:     u8 n <= 9, u16 n <= 122, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_seq.h"

static seq_t A101438_fwd(idx_t n)
{
    seq_t k;
    if (n & 1U) k = (seq_t)n;
    else k = (seq_t)n - 1;
    seq_t t = (seq_t)2 * k * k;
    seq_t delta = isqrt_seq(t) >> 1;
    if (n & 1U) return (seq_t)1 + delta;
    return (seq_t)n + delta;
}

extern seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t m = (seq_t)n;

    /* odd index 2j-1 */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A101438_fwd(2 * mid - 1) >= m) hi = mid;
        else lo = mid + 1;
    }
    if (A101438_fwd(2 * lo - 1) == m) return (seq_t)(2 * lo - 1);

    /* even index 2j */
    lo = 1; hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A101438_fwd(2 * mid) >= m) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)(2 * lo);
}
