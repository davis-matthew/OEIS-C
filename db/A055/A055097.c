/*
 * A055097  Number of divisors for each term in the triangle A055096. It is 2
 *          for primes (all of the form 4k+1).
 * https://oeis.org/A055097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = number of divisors of A055096(n+1), where A055096 lists
 *            k^2+r^2 (r>=2, 1<=k<=r-1) by rows; computed by trial division
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A055097_term(idx_t n) {
    /* A055096(n+1): zero-based position idx = n-1 */
    uint64_t idx = (uint64_t)n - 1;
    uint64_t low = 0, high = 4000000001ULL;
    while (low < high) {
        uint64_t mid = (low + high + 1) / 2;
        unsigned __int128 val = (unsigned __int128)mid * (mid - 1) / 2;
        if (val <= idx) low = mid; else high = mid - 1;
    }
    uint64_t t = low;
    uint64_t r = t + 1;
    uint64_t C = (uint64_t)(((unsigned __int128)t * (t - 1)) / 2);
    uint64_t k = idx - C + 1;
    return k * k + r * r;
}

seq_t a(idx_t n) {
    uint64_t m = A055097_term(n);
    uint64_t cnt = 1;
    uint64_t e = 0;
    while ((m & 1) == 0) { m >>= 1; e++; }
    cnt *= (e + 1);
    for (uint64_t d = 3; d * d <= m; d += 2) {
        if (m % d == 0) {
            e = 0;
            while (m % d == 0) { m /= d; e++; }
            cnt *= (e + 1);
        }
    }
    if (m > 1) cnt *= 2;
    return (seq_t)cnt;
}
