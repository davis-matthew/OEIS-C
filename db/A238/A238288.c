/*
 * A238288  Triangle read by rows T(n,k), n>=1, k>=1, in which column k lists
 *          the positive integers interleaved with k-1 zeros, but starting
 *          from 2*k at row k^2.
 * https://oeis.org/A238288
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   Row N has floor(sqrt(N)) terms; T(N,k) = k + N/k if k divides N,
 *            else 0 (k = 1..floor(sqrt(N))). Row start index found by binary
 *            search on S(N) = Sum_{j<=N} floor(sqrt(j))
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A238288_S(uint64_t N)
{
    if (N == 0) return 0;
    uint64_t lo = 0, hi = 4294967296ULL;
    while (hi - lo > 1) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * mid <= N) lo = mid; else hi = mid;
    }
    unsigned __int128 r = lo;
    return r * ((unsigned __int128)N + 1) - r * (r + 1) * (2 * r + 1) / 6;
}

seq_t a(idx_t n)
{
    uint64_t idx = (uint64_t)n;
    uint64_t lo = 1, hi = idx;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A238288_S(mid) >= (unsigned __int128)idx) hi = mid; else lo = mid + 1;
    }
    uint64_t N = lo;
    uint64_t k = (uint64_t)(idx - (uint64_t)A238288_S(N - 1));
    if (N % k == 0)
        return (seq_t)k + (seq_t)(N / k);
    return (seq_t)0;
}
