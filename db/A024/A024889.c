/*
 * A024889  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A023531, t = A023533.
 * https://oeis.org/A024889
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor(n/2)} A023531(j)*A023533(n-j+1), with
 *            A023531(j)=1 iff j=m(m+3)/2, A023533(i)=1 iff i=m(m+1)(m+2)/6
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 4999 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A024889_tet(uint64_t m)
{
    return (unsigned __int128)m * (m + 1) * (m + 2) / 6;
}

static int A024889_is_tetra(uint64_t x)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 23;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A024889_tet(mid) < (unsigned __int128)x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return A024889_tet(lo) == (unsigned __int128)x;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n / 2;
    seq_t count = 0;
    for (uint64_t m = 1;; m++) {
        uint64_t j = m * (m + 3) / 2;
        if (j > k)
            break;
        if (A024889_is_tetra((uint64_t)n - j + 1))
            count++;
    }
    return count;
}
