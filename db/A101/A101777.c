/*
 * A101777  Triangle read by rows where n-th row is the lexicographically
 *          least set of n not-necessarily-distinct primes summing to
 *          A100555(n)-1.
 * https://oeis.org/A101777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row n of the triangle is the lexicographically least multiset of
 *            n primes with sum m^2-1, where m = ceil(sqrt(2n+1)) (A100555(n)
 *            = m^2); computed by greedy search with a feasibility test
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A101777_isp(unsigned long long x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0) return false;
    for (unsigned long long d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

/* can R be written as a sum of k primes? */
static bool A101777_feasible(unsigned long long R, unsigned long long k)
{
    if (k == 0) return R == 0;
    if (k == 1) return A101777_isp(R);
    if (R < 2 * k) return false;
    if (k == 2) {
        if (R % 2 == 0) return true;
        return A101777_isp(R - 2);
    }
    return true;
}

seq_t a(idx_t n)
{
    unsigned long long N = (unsigned long long)n;
    /* find row r: r(r-1)/2 < N <= r(r+1)/2 */
    unsigned long long lo = 1, hi = 6000000000ULL;
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= N) hi = mid; else lo = mid + 1;
    }
    unsigned long long r = lo;
    unsigned long long j = N - r * (r - 1) / 2; /* position in row, 1-based */

    /* m = ceil(sqrt(2r+1)) */
    unsigned long long v = 2 * r + 1;
    unsigned long long m = 1;
    while (m * m < v) m++;
    unsigned long long R = m * m - 1;
    unsigned long long k = r;

    unsigned long long pick = 2;
    for (unsigned long long i = 1; i <= j; i++) {
        unsigned long long p = 2;
        for (;; p++) {
            if (!A101777_isp(p)) continue;
            if (p > R) break;
            if (A101777_feasible(R - p, k - 1)) break;
        }
        pick = p;
        R -= p;
        k--;
    }
    return (seq_t)pick;
}
