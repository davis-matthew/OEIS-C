/*
 * A308699  Smallest m >= n such that 1 - m! / ((m-n)!*m^n) < 1/2.
 * https://oeis.org/A308699
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m >= n with prod_{k<n} (1 - k/m) > 1/2, i.e.
 *            sum_{k<n} log1p(-k/m) > -log 2, tested in long double with
 *            compensated summation, m found by binary search
 * Range:     u8 n <= 19, u16 n <= 301, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <math.h>

/* true iff prod_{k<n} (1 - k/m) > 1/2, i.e. S(m) = sum_{k<n} log1p(-k/m) >
   -log 2. (The old double sum of log(m-k) against n log m cancelled away the
   precision it needed: the margin between m and m-1 is about 1e-8 at
   n = 5000.)
   For n < 1000, S is summed directly in long double (compensated). For larger
   n, S(m) = -sum_{j>=1} P_j(n) / (j m^j) with P_j(n) = sum_{k<n} k^j
   (Faulhaber); the answer has m > n^2/2, so k/m < 2/n and the terms past
   j = 12 are below 1e-30: each test is O(1) instead of O(n). */
#define A308699_J 12
static long double A308699_P[A308699_J + 1];
static idx_t A308699_Pn = 0;

static void A308699_powersums(idx_t n)
{
    /* Bernoulli numbers, B_1 = -1/2 (sums to n-1) */
    static const long double Bn[A308699_J + 1] = {
        1.0L, -0.5L, 1.0L / 6, 0.0L, -1.0L / 30, 0.0L, 1.0L / 42, 0.0L,
        -1.0L / 30, 0.0L, 5.0L / 66, 0.0L, -691.0L / 2730};
    long double N = (long double)n;
    int jj, i;
    for (jj = 1; jj <= A308699_J; jj++) {
        long double s = 0.0L, c = 1.0L;           /* c = C(jj+1, i) */
        for (i = 0; i <= jj; i++) {
            s += c * Bn[i] * powl(N, (long double)(jj + 1 - i));
            c = c * (long double)(jj + 1 - i) / (long double)(i + 1);
        }
        A308699_P[jj] = s / (long double)(jj + 1);
    }
    A308699_Pn = n;
}

static bool holds_log(idx_t n, idx_t m)
{
    const long double LN2 = 0.693147180559945309417232121458176568L;
    long double M = (long double)m;
    if (n == 0) return true;
    if (n < 1000 || (long double)m < (long double)n * (long double)n / 4) {
        long double s = 0.0L, c = 0.0L;
        idx_t k;
        for (k = 1; k < n; ++k) {
            long double y = log1pl(-(long double)k / M) - c, t = s + y;
            c = (t - s) - y;
            s = t;
        }
        return s > -LN2;
    } else {
        long double s = 0.0L, mp = 1.0L;
        int jj;
        if (A308699_Pn != n) A308699_powersums(n);
        for (jj = 1; jj <= A308699_J; jj++) {
            mp *= M;
            s -= A308699_P[jj] / ((long double)jj * mp);
        }
        return s > -LN2;
    }
}

/* Main sequence function */
seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;

    /* If the smallest possible m already satisfies the condition. */
    if (holds_log(n, n))
        return (seq_t)n;

    /* Bracket around m ~ n^2 / (2 log 2) (birthday bound), then bisect. */
    idx_t lo = n, hi = (idx_t)((long double)n * (long double)n / 1.3862943611198906L) + n + 2;
    {
        idx_t l2 = (idx_t)((long double)n * (long double)n / 1.3862943611198906L);
        if (l2 > n + 2 && !holds_log(n, l2 - n)) lo = l2 - n;
    }
    while (!holds_log(n, hi))
        hi *= 2;

    /* Binary search for the smallest m in (lo, hi] with holds_log true. */
    while (lo + 1 < hi)
    {
        idx_t mid = lo + (hi - lo) / 2;
        if (holds_log(n, mid))
            hi = mid;
        else
            lo = mid;
    }
    return (seq_t)hi;
}
