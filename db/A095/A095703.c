/*
 * A095703  Integer part of the (positive) solution to x^x = 10^n.
 * https://oeis.org/A095703
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) is the integer part of the (positive) solution of x^x =
 *            10^n. Since y·log10(y) is strictly increasing for y ≥ 1, a(n) =
 *            max{y∈ℕ : y·log10(y) ≤ n}
 * Range:     u8 n <= 616, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>

seq_t a(idx_t n)
{
    if (n == 0)          /* 1^1 = 1 = 10^0 */
        return (seq_t)1;

    /* Upper bound: solution is < n, n+10 is comfortably larger. */
    uint64_t lo = 1;
    uint64_t hi = n + 10;   /* hi guaranteed to satisfy hi·log10(hi) > n */

    long double target = (long double)n;

    /* Binary search for first y with y·log10(y) > n. For y = 10^j the
       product j*10^j is an integer and n can equal it (x = 1000 at n = 3000),
       so that case is compared exactly; for any other y, y·log10(y) is
       irrational and the long double comparison decides. */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t p = 1, j = 0;
        int le;
        while (p < mid && p <= UINT64_MAX / 10) { p *= 10; j++; }
        if (p == mid)
            le = (unsigned __int128)j * mid <= (unsigned __int128)n;
        else
            le = (long double)mid * log10l((long double)mid) <= target;
        if (le)
            lo = mid + 1;
        else
            hi = mid;
    }
    /* lo is first y with y·log10(y) > n, so answer is lo‑1. */
    return (seq_t)(lo - 1);
}
