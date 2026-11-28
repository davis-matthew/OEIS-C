/*
 * A025073  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023532, t = A000201 (lower Wythoff sequence).
 * https://oeis.org/A025073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = Sum_{i=1..k} s(i)*t(N-i+1) with N = m+1 (OEIS offset
 *            shift), k = floor(N/2), s = A023532 (s(i)=0 iff 8i+9 is a
 *            square), t = A000201 (t(j)=floor(j*phi)=(j+isqrt(5j^2))/2)
 * Range:     u8 n <= 22, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 63, r = 0;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == x) return mid;
        if (sq < x) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

static int A023532_a(uint64_t i)
{
    unsigned __int128 v = (unsigned __int128)8 * i + 9;
    uint64_t s = A_isqrt(v);
    return ((unsigned __int128)s * s == v) ? 0 : 1;
}

static uint64_t A000201_a(uint64_t j)
{
    unsigned __int128 J = j;
    uint64_t r = A_isqrt(5 * J * J);
    return (uint64_t)((J + r) / 2);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    uint64_t k = N / 2;
    seq_t sum = 0;
    for (uint64_t i = 1; i <= k; i++) {
        if (A023532_a(i))
            sum += (seq_t)A000201_a(N - i + 1);
    }
    return sum;
}
