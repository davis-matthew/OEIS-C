/*
 * A268724  Square array A(i,j) = A006068(i) * A006068(j), read by
 *          antidiagonals as A(1,1), A(1,2), A(2,1), A(1,3), A(2,2), A(3,1),
 *          ...
 * https://oeis.org/A268724
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A006068(i)*A006068(j), where n is the k-th term of
 *            antidiagonal d (A(1,d), A(2,d-1), ..., A(d,1)), i = k, j =
 *            d+1-k; A006068(m) = m XOR floor(m/2) XOR floor(m/4) XOR
 * Range:     u8 n <= 260, u16 n <= 15051, u32 n <= 15051, u64 n <= 15051,
 *            u128 n <= 15051, big any n
 * Validated: full, pass, 15051 terms through n = 15051 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A006068_a(idx_t n)
{
    seq_t result = (seq_t)n;
    seq_t shifted = (seq_t)n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

seq_t a(idx_t n)
{
    /* smallest d with d(d+1)/2 >= n */
    uint64_t lo = 1, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t t = (mid % 2 == 0) ? (mid / 2) * (mid + 1) : mid * ((mid + 1) / 2);
        if (t >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    uint64_t d = lo;
    uint64_t prev = (d % 2 == 0) ? (d / 2) * (d - 1) : d * ((d - 1) / 2);
    uint64_t i = (uint64_t)n - prev;
    uint64_t j = d + 1 - i;
    return A006068_a((idx_t)i) * A006068_a((idx_t)j);
}
