/*
 * A023604  Convolution of A023532 and A023533.
 * https://oeis.org/A023604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A023532(n-j+1)*A023533(j), offset 1;
 *            A023533(j)=1 only for tetrahedral j=m(m+1)(m+2)/6, A023532(k)=0
 *            iff 8k+9 is a perfect square
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A023604_special(uint64_t k)
{
    unsigned __int128 val = (unsigned __int128)8 * k + 9;
    uint64_t lo = 0, hi = (uint64_t)1 << 35;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * mid < val) lo = mid + 1;
        else hi = mid;
    }
    return (unsigned __int128)lo * lo == val;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t count = 0;
    uint64_t m;
    for (m = 1; ; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t > (unsigned __int128)N) break;
        if (!A023604_special(N - (uint64_t)t + 1)) count++;
    }
    return (seq_t)count;
}
