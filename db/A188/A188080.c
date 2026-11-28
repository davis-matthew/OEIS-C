/*
 * A188080  Positions of 0 in A188079; complement of A188081.
 * https://oeis.org/A188080
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A188079(m)=0, where
 *            A188079(m)=floor(m*sqrt(3))-10-floor((m-6)*sqrt(3)); computed by
 *            binary search using an O(1) telescoped count of zeros up to N
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static int64_t A188080_fl(int64_t m)
{
    /* floor(m*sqrt(3)) for any integer m */
    uint64_t j = (m >= 0) ? (uint64_t)m : (uint64_t)(-m);
    unsigned __int128 v = (unsigned __int128)3 * j * j;
    uint64_t s = (uint64_t)sqrt((double)v);
    while ((unsigned __int128)s * s > v) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= v) s++;
    if (m >= 0) return (int64_t)s;
    if (j == 0) return 0;
    return -((int64_t)s + 1);
}

/* number of m in 1..N with A188079(m) = 0 */
static int64_t A188080_zeros(int64_t N)
{
    int64_t S = 0, T = 0, m;
    for (m = N - 5; m <= N; m++) S += A188080_fl(m);
    for (m = -5; m <= 0; m++) T += A188080_fl(m);
    int64_t ones = S - T - 10 * N;
    return N - ones;
}

seq_t a(idx_t n)
{
    int64_t k = (int64_t)n;
    int64_t lo = 1, hi = 2 * k + 10;
    while (lo < hi) {
        int64_t mid = lo + (hi - lo) / 2;
        if (A188080_zeros(mid) >= k) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
