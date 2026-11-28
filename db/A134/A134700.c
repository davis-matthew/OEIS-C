/*
 * A134700  Triangle read by rows: A000012 * A051731^2.
 * https://oeis.org/A134700
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = A006218(floor(r/k)) = Sum_{i=1..floor(r/k)}
 *            floor(floor(r/k)/i), for row r, column k, 1<=k<=r; a(n) is the
 *            triangle read by rows
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A134700_isqrt(uint64_t n) {
    if (n == 0) return 0;
    uint64_t x = n, y = (x + 1) / 2;
    while (y < x) { x = y; y = (x + n / x) / 2; }
    return x;
}

static seq_t A134700_D(uint64_t m) {
    if (m == 0) return (seq_t)0;
    uint64_t s = A134700_isqrt(m);
    seq_t res = 0;
    for (uint64_t i = 1; i <= s; i++) res += (seq_t)(m / i);
    res = res * 2 - (seq_t)s * (seq_t)s;
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t N = (uint64_t)n;
    /* smallest r with r(r+1)/2 >= N */
    uint64_t r = A134700_isqrt(2 * (N / 2 + 1)); /* rough start, adjusted below */
    if (r > 0) r--;
    if (r < 1) r = 1;
    while ((unsigned __int128)r * (r + 1) / 2 < N) r++;
    while (r > 1 && (unsigned __int128)(r - 1) * r / 2 >= N) r--;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = N - before;
    return A134700_D(r / k);
}
