/*
 * A158951  Triangle read by rows, A051731 * A158948.
 * https://oeis.org/A158951
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j|n, j>=k} B(j,k), where B = A158948: B(j,1) =
 *            ceil(j/2), and for k>=2, B(j,k) = 1 if j+k is even, else 0. a(n)
 *            is T(r,k) with n flattened row-major (row r, column k)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A158951_term(uint64_t j, uint64_t k)
{
    if (j < k) return (seq_t)0;
    if (k == 1) return (seq_t)((j + 1) / 2);
    return (seq_t)(((j + k) & 1) == 0 ? 1 : 0);
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    if (hi > 6500000000ULL) hi = 6500000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;

    seq_t sum = 0;
    for (uint64_t d = 1; d * d <= r; ++d) {
        if (r % d == 0) {
            sum += A158951_term(d, k);
            uint64_t e = r / d;
            if (e != d) sum += A158951_term(e, k);
        }
    }
    return sum;
}
