/*
 * A331195  Three-column table read by rows: triples (i,j,k) in order sorted
 *          from the left.
 * https://oeis.org/A331195
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   a(3m+r) = r-th entry of the m-th triple (i,j,k), i>=j>=k>=0, in
 *            lexicographic order; a(3n)=A056556(n), a(3n+1)=A056557(n),
 *            a(3n+2)=A056558(n). Computed by binary search on tetrahedral
 *            numbers
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A331195_u128;

static A331195_u128 A331195_tet(uint64_t x)
{
    return (A331195_u128)x * (x + 1) * (x + 2) / 6;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)(n / 3);
    unsigned r = (unsigned)(n % 3);

    /* largest X with X(X+1)(X+2)/6 <= m */
    uint64_t lo = 0, hi = 5000000ULL;
    while (lo < hi) {
        uint64_t mid = (lo + hi + 1) >> 1;
        if (A331195_tet(mid) <= m)
            lo = mid;
        else
            hi = mid - 1;
    }
    uint64_t X = lo;
    uint64_t d = (uint64_t)(m - A331195_tet(X));

    /* largest Y with Y(Y+1)/2 <= d */
    uint64_t l2 = 0, h2 = X + 1;
    while (l2 < h2) {
        uint64_t mid = (l2 + h2 + 1) >> 1;
        if ((A331195_u128)mid * (mid + 1) / 2 <= d)
            l2 = mid;
        else
            h2 = mid - 1;
    }
    uint64_t Y = l2;
    uint64_t Z = d - (uint64_t)((A331195_u128)Y * (Y + 1) / 2);

    if (r == 0) return (seq_t)X;
    if (r == 1) return (seq_t)Y;
    return (seq_t)Z;
}
