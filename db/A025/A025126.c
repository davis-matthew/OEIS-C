/*
 * A025126  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A023533, t = A014306.
 * https://oeis.org/A025126
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(N-i+1) with N = n+1, k = floor(N/2),
 *            s = A023533 (1 iff i is tetrahedral m(m+1)(m+2)/6, m>=1), t =
 *            A014306 (0 iff tetrahedral, else 1). The listed a(n) matches
 *            this sum at N = n+1
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A025126_tet(uint64_t m)
{
    return m * (m + 1) * (m + 2) / 6;
}

static int A025126_is_tet(uint64_t j)
{
    uint64_t m = 1;
    uint64_t v;
    while ((v = A025126_tet(m)) < j) {
        m++;
    }
    return v == j;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    uint64_t k = N / 2;
    seq_t sum = 0;
    uint64_t m = 1;
    for (;;) {
        uint64_t i = A025126_tet(m);
        if (i > k) break;
        uint64_t j = N - i + 1;
        if (!A025126_is_tet(j)) {
            sum += 1;
        }
        m++;
    }
    return sum;
}
