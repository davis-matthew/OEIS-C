/*
 * A256989  One-based column index of n in array A256995.
 * https://oeis.org/A256989
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 1 if A213714(n) = 0, else 1 +
 *            a(A213714(n)), where A213714 is the inverse of A005187(k) = 2k -
 *            popcount(k). Computed iteratively with a binary search for the
 *            inverse
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A005187_f(idx_t k) {
    idx_t r = 0;
    while (k > 0) {
        r += k;
        k >>= 1;
    }
    return r;
}

/* inverse of A005187: k with A005187(k) = n, else 0 */
static idx_t A213714_inv(idx_t n) {
    if (n == 0) return 0;
    idx_t lo = 1, hi = n;
    while (lo <= hi) {
        idx_t mid = lo + (hi - lo) / 2;
        idx_t v = A005187_f(mid);
        if (v == n) return mid;
        if (v < n) lo = mid + 1;
        else hi = mid - 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    while (n > 1) {
        idx_t k = A213714_inv(n);
        ++count;
        if (k == 0) break;
        n = k;
    }
    return (seq_t)count;
}
