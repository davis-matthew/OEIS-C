/*
 * A134699  Triangle read by rows: A051731^2 * A000012.
 * https://oeis.org/A134699
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{m=k..n, m|n} tau(n/m), where tau = A000005 (number
 *            of divisors); a(n) is T read by rows, 1 <= k <= n
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A134699_tau(uint64_t x)
{
    uint64_t res = 1;
    for (uint64_t p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            uint64_t e = 0;
            while (x % p == 0) { x /= p; e++; }
            res *= (e + 1);
        }
    }
    if (x > 1) res *= 2;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)1 << 33;
    if (hi > n) hi = n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= n) hi = mid; else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;

    seq_t sum = 0;
    for (uint64_t m = k; m <= r; m++) {
        if (r % m == 0)
            sum += (seq_t)A134699_tau(r / m);
    }
    return sum;
}
