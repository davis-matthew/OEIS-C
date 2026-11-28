/*
 * A194900  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194899; an interspersion.
 * https://oeis.org/A194900
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = r(r-1)/2 + (1 + #{j in 1..r : frac(j*sqrt(12)) <
 *            frac(n*sqrt(12))}), where r = n+k-1, i.e. the position of the
 *            k-th occurrence of n in A194899 (row r of the triangle); the
 *            array is read by antidiagonals, T(1,d), T(2,d-1), ..., T(d,1)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* floor(j*sqrt(12)) = floor(sqrt(12*j^2)); the binary search stays below 4j, so mid*mid cannot overflow */
static uint64_t A194900_fl(uint64_t j)
{
    uint64_t x = 12 * j * j;
    uint64_t lo = 0, hi = 4 * j + 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t d = 1;
    while (d * (d + 1) / 2 < (uint64_t)n) ++d;
    uint64_t i = (uint64_t)n - (d - 1) * d / 2;   /* 1-based position on antidiagonal */
    uint64_t row = i;
    uint64_t col = d + 1 - i;
    uint64_t r = row + col - 1;                   /* triangle row of the col-th occurrence */
    uint64_t k = row;
    uint64_t fk = A194900_fl(k);
    uint64_t cnt = 0;
    for (uint64_t j = 1; j <= r; ++j) {
        if (j == k) continue;
        uint64_t fj = A194900_fl(j);
        uint64_t dd = j > k ? j - k : k - j;
        uint64_t fd = fj > fk ? fj - fk : fk - fj;
        /* for lo<hi: frac(lo*x) < frac(hi*x) iff 12*(hi-lo)^2 > (f(hi)-f(lo))^2 */
        bool cond = 12 * dd * dd > fd * fd;
        if (j < k) {
            if (cond) ++cnt;
        } else {
            if (!cond) ++cnt;
        }
    }
    seq_t res = (seq_t)(r * (r - 1) / 2);
    res += (seq_t)(1 + cnt);
    return res;
}
