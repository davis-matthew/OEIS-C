/*
 * A347737  Zero together with the partial sums of A238005.
 * https://oeis.org/A347737
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006463(n+1) - A060831(n), where A006463(N) =
 *            m*(m^2+3r-1)/3 with N = m(m+1)/2 + r, 0<=r<=m, and A060831(n) =
 *            Sum_{d odd, d<=n} floor(n/d)
 * Range:     u8 n <= 61, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t a347737_isqrt(idx_t n)
{
    uint64_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= (unsigned __int128)n) lo = mid;
        else hi = mid - 1;
    }
    return (idx_t)lo;
}

static seq_t a347737_A006463(idx_t N)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 33;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 <= (unsigned __int128)N) lo = mid;
        else hi = mid - 1;
    }
    idx_t m = (idx_t)lo;
    idx_t r = (idx_t)((unsigned __int128)N - (unsigned __int128)m * (m + 1) / 2);
    seq_t M = (seq_t)m;
    return M * (M * M + (seq_t)3 * (seq_t)r - 1) / 3;
}

static seq_t a347737_A060831(idx_t n)
{
    if (n == 0) return 0;
    idx_t s = a347737_isqrt(n);
    seq_t total = 0;
    for (idx_t d = 1; d <= s; d += 2)
        total += (seq_t)(n / d);
    for (idx_t q = 1; q <= s; q++)
        total += (seq_t)(n / q / 2 + (n / q) % 2 * 0 + ((n / q) % 2)); /* (x+1)/2 */
    total -= (seq_t)((s + 1) / 2) * (seq_t)s;
    return total;
}

seq_t a(idx_t n)
{
    return a347737_A006463(n + 1) - a347737_A060831(n);
}
